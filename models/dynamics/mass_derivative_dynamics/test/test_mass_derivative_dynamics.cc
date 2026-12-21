// Copyright 2026 National Aeronautics and Space Administration
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.
#include "../include/mass_derivative_dynamics.hh"

#include "jeod/models/dynamics/dyn_body/include/dyn_body.hh"
#include "jeod/models/dynamics/dyn_body/verif/mock/dyn_body_mock.hh"
#include "jeod/models/dynamics/mass/include/mass_properties.hh"
#include "jeod/models/utils/math/include/vector3.hh"
#include "jeod/models/utils/message/verif/mock/message_handler_mock.hh"
#include "mocks/cml/cml_message_mock.hh"

#include <array>
#include <cstddef>
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <memory>
#include <ostream>
#include <string>

namespace {

// Allows us to manipulate the internals of a DynBody for testing purposes.
class FriendlyMockDynBody : public MockDynBody {
public:
    // Mocks an attachment.
    void set_dyn_parent(jeod::DynBody* parent) {
        dyn_parent = parent;
    }
    // Clears an attachment. If we don't do this, we'd get a segfault in JEOD as it
    // attempts to find the attachment in the mass link tree.
    ~FriendlyMockDynBody() override {dyn_parent = nullptr;}
};

// Driver class which contains common setup variables and logic.
class MassDerivativeDynamicsUnitTest : public testing::Test {
public:
    // Mocks
    MockMessageHandler jeod_message_handler;
    std::unique_ptr<FriendlyMockDynBody> dyn_body;

    // Common configuration variables
    double inertia[3][3] {{1.0, 0.0, 0.0}, {0.0, 1.0, 0.0}, {0.0, 0.0, 1.0}};
    double r_nozzle[3] {10.0, 0.0, 0.0};
    double r_propellant[3] {1.0, 0.0, 0.0};

    // "Sim" variables
    double time {};
    double mass {1.0};

protected:
    void SetUp() override {
        // We're not interested in any of the JEOD message handler warnings.
        EXPECT_CALL(jeod_message_handler, process_message).Times(testing::AnyNumber());
        dyn_body = std::make_unique<FriendlyMockDynBody>();
    }
};

// Test constructing the object with invalid arguments
TEST_F(MassDerivativeDynamicsUnitTest, InvalidConstruction) {
    using testing::_;
    using testing::HasSubstr;

    testing::StrictMock<cml::message::Mock> cml_message_mock;
    const double propellant_mass {};

    EXPECT_CALL(cml_message_mock,
        publish(cml::message::Fail, _, _, HasSubstr("The position vectors are NULL"))).Times(3);

    // Nozzle position is a null pointer.
    const cml::MassDerivativeDynamics test1(time, propellant_mass, inertia, r_propellant, nullptr, *dyn_body);

    // Propellant position is a null pointer.
    const cml::MassDerivativeDynamics test2(time, propellant_mass, inertia, nullptr, r_nozzle, *dyn_body);

    // Both positions are null pointers.
    const cml::MassDerivativeDynamics test3(time, propellant_mass, inertia, nullptr, nullptr, *dyn_body);
}

// Test attempting to enable velocity effects while the vehicle DynBody is not the root body.
TEST_F(MassDerivativeDynamicsUnitTest, IncludeVelocityEffectNotRootBody) {
    using testing::_;
    using testing::HasSubstr;

    testing::StrictMock<cml::message::Mock> cml_message_mock;
    const jeod::MassProperties propellant_mass_props {};

    cml::MassDerivativeDynamics article(time, propellant_mass_props, r_nozzle, *dyn_body);

    // Create a dummy parent body and attach our vehicle as its child.
    FriendlyMockDynBody parent_body;
    dyn_body->set_dyn_parent(&parent_body);
    EXPECT_FALSE(dyn_body->is_root_body());

    // A non-root body can't have a pseudo-dv term.
    EXPECT_CALL(cml_message_mock,
        publish(cml::message::Error, _, _, HasSubstr("This not a root-body so pseudo_dv will not be applied")));
    article.set_include_velocity_effect(true);
}

/*---------------------------------------------------------------------------------------------
 * Scenario sweeps
 *
 * Test the model with a variety of initial conditions and compare against expected pseudo
 * forces and torques.
 *--------------------------------------------------------------------------------------------*/
inline constexpr std::size_t num_cycles = 11;

// One sweep sample.
struct SweepStep {
    double mass;
    std::array<double, 3> expected_pseudo_torque;
    std::array<double, 3> expected_pseudo_force;
};

// Fully parameterized scenario with inputs and expected outputs.
struct Scenario {
    std::string name;
    std::array<double, 3> initial_ang_vel {0.0, 0.0, 1.0};
    std::array<double, 3> r_nozzle {10.0, 0.0, 0.0};
    double initial_mass {10.0};
    std::array<SweepStep, num_cycles> steps {};
};

// Teach gtest how to print the scenario.
[[maybe_unused]] void PrintTo(const Scenario& scenario, std::ostream* os) {
    *os << scenario.name;
}

class MassDerivativeDynamicsSweepTest :
    public MassDerivativeDynamicsUnitTest,
    public testing::WithParamInterface<Scenario> {};

// Logic which runs each test.
TEST_P(MassDerivativeDynamicsSweepTest, Update) {
    using testing::DoubleNear;
    using testing::Pointwise;

    const Scenario& scenario = GetParam();
    mass = scenario.initial_mass;
    jeod::Vector3::copy(scenario.initial_ang_vel.data(), dyn_body->composite_body.state.rot.ang_vel_this);
    jeod::Vector3::copy(scenario.r_nozzle.data(), r_nozzle);

    cml::MassDerivativeDynamics article(time, mass, inertia, r_propellant, r_nozzle, *dyn_body);
    article.subscribe();
    article.initialize();

    for (const auto& step : scenario.steps) {
        time += 1.0;
        mass = step.mass;
        article.update();

        // Floating point comparison tolerance.
        constexpr double tolerance = 1e-12;

        EXPECT_THAT(step.expected_pseudo_torque, Pointwise(DoubleNear(tolerance), article.pseudo_torque));
        EXPECT_THAT(step.expected_pseudo_force, Pointwise(DoubleNear(tolerance), article.pseudo_force));
    }
}

// Define the test scenarios. Return the requested scenario by index.
Scenario make_scenario(const std::size_t scenario_index) {
    std::array<double, num_cycles> mass {};
    std::array<std::array<double, 3>, num_cycles> expected_pseudo_force {};
    std::array<std::array<double, 3>, num_cycles> expected_pseudo_torque {};
    Scenario scenario;

    switch (scenario_index) {
        // This run tests the effect of releasing the mass along the x-axis while it is
        // spinning about the z-axis. Consequential torque should be about the z-axis.
        // The propellant CoM is offset from the vehicle CoM to ensure that the
        // propellant offset is accounted for. delta-Inertia ~ (10^2) - (1^2) = 99.
        case 1:
            scenario.name = "ReleaseXAxisSpinningAboutZAxis";
            mass = {9.0, 8.0, 7.0, 6.0, 5.0, 4.0, 3.0, 2.0, 1.0, 0.0, 0.0};
            expected_pseudo_force = {{
                {0.0, -10.0, 0.0},
                {0.0, -10.0, 0.0},
                {0.0, -10.0, 0.0},
                {0.0, -10.0, 0.0},
                {0.0, -10.0, 0.0},
                {0.0, -10.0, 0.0},
                {0.0, -10.0, 0.0},
                {0.0, -10.0, 0.0},
                {0.0, -10.0, 0.0},
                {0.0, -10.0, 0.0},
                {0.0, 5.0, 0.0},
            }};
            expected_pseudo_torque = {{
                {0.0, 0.0, -99.0},
                {0.0, 0.0, -99.0},
                {0.0, 0.0, -99.0},
                {0.0, 0.0, -99.0},
                {0.0, 0.0, -99.0},
                {0.0, 0.0, -99.0},
                {0.0, 0.0, -99.0},
                {0.0, 0.0, -99.0},
                {0.0, 0.0, -99.0},
                {0.0, 0.0, -99.0},
                {0.0, 0.0, 49.5},
            }};
            break;

        // This run tests the effect of releasing the mass along the x-axis while it is
        // spinning about the  y- and z-axes. Because the mass motion is purely x-axis,
        // it should have the same delta-inertia effect on the y- and z-axes and the
        // torque on both axes should match and have the same component on each axis as
        // test case 1 delta-Inertia ~ (10^2) - (1^2) = 99.
        case 2:
            scenario.name = "ReleaseXAxisSpinningAboutYZAxes";
            scenario.initial_ang_vel = {0.0, 1.0, 1.0};
            mass = {9.0, 8.0, 7.0, 6.0, 5.0, 4.0, 3.0, 2.0, 1.0, 0.0, 0.0};
            expected_pseudo_torque = {{
                {0.0, -99.0, -99.0},
                {0.0, -99.0, -99.0},
                {0.0, -99.0, -99.0},
                {0.0, -99.0, -99.0},
                {0.0, -99.0, -99.0},
                {0.0, -99.0, -99.0},
                {0.0, -99.0, -99.0},
                {0.0, -99.0, -99.0},
                {0.0, -99.0, -99.0},
                {0.0, -99.0, -99.0},
                {0.0, 49.5, 49.5},
            }};
            expected_pseudo_force = {{
                {0.0, -10.0, 10.0},
                {0.0, -10.0, 10.0},
                {0.0, -10.0, 10.0},
                {0.0, -10.0, 10.0},
                {0.0, -10.0, 10.0},
                {0.0, -10.0, 10.0},
                {0.0, -10.0, 10.0},
                {0.0, -10.0, 10.0},
                {0.0, -10.0, 10.0},
                {0.0, -10.0, 10.0},
                {0.0, 5.0, -5.0},
            }};
            break;

        // This run tests the effect of releasing the mass at a point with a slight
        // y-axis offset from the x-axis while it is spinning about the z-axis.
        // Because the mass motion is purely in the x-y plane and the angular velocity
        // is along the z-axis, the torque should be oriented along the z-axis.
        // delta-Inertia ~ ((10^2) + (2^2) - (1^2) = 103.
        case 3:
            scenario.name = "ReleaseYOffsetSpinningAboutZAxis";
            scenario.r_nozzle = {10.0, 2.0, 0.0};
            mass = {9.0, 8.0, 7.0, 6.0, 5.0, 4.0, 3.0, 2.0, 1.0, 0.0, 0.0};
            expected_pseudo_torque = {{
                {0.0, 0.0, -103.0},
                {0.0, 0.0, -103.0},
                {0.0, 0.0, -103.0},
                {0.0, 0.0, -103.0},
                {0.0, 0.0, -103.0},
                {0.0, 0.0, -103.0},
                {0.0, 0.0, -103.0},
                {0.0, 0.0, -103.0},
                {0.0, 0.0, -103.0},
                {0.0, 0.0, -103.0},
                {0.0, 0.0, 51.5},
            }};
            expected_pseudo_force = {{
                {2.0, -10.0, 0.0},
                {2.0, -10.0, 0.0},
                {2.0, -10.0, 0.0},
                {2.0, -10.0, 0.0},
                {2.0, -10.0, 0.0},
                {2.0, -10.0, 0.0},
                {2.0, -10.0, 0.0},
                {2.0, -10.0, 0.0},
                {2.0, -10.0, 0.0},
                {2.0, -10.0, 0.0},
                {-1.0, 5.0, 0.0},
            }};
            break;

        // This run tests the effect of releasing the mass at a point with a slight
        // y-axis offset from the x-axis while it is spinning about the y- and z-axes.
        // Because the mass motion is in the x-y plane, there is an x-y cross-coupling
        // in the delta-inertia that should produce a torque about the x-axis of
        // magnitude (xy)_N - (xy)_P = 20 - 0 = 20.
        // There is no angular velocity on the x-axis, so the cross-coupling does not
        // affect the torque on the y-axis, which should therefore match the "99" from
        // test case 2.
        // The torque on the z-axis should match the "103" from test case 3 because there is
        // no cross-coupling associated with the z-axis.
        case 4:
            scenario.name = "ReleaseYOffsetXSpinningAboutYZAxes";
            scenario.r_nozzle = {10.0, 2.0, 0.0};
            scenario.initial_ang_vel = {0.0, 1.0, 1.0};
            mass = {9.0, 8.0, 7.0, 6.0, 5.0, 4.0, 3.0, 2.0, 1.0, 0.0, 0.0};
            expected_pseudo_torque = {{
                {20.0, -99.0, -103.0},
                {20.0, -99.0, -103.0},
                {20.0, -99.0, -103.0},
                {20.0, -99.0, -103.0},
                {20.0, -99.0, -103.0},
                {20.0, -99.0, -103.0},
                {20.0, -99.0, -103.0},
                {20.0, -99.0, -103.0},
                {20.0, -99.0, -103.0},
                {20.0, -99.0, -103.0},
                {-10.0, 49.5, 51.5},
            }};
            expected_pseudo_force = {{
                {2.0, -10.0, 10.0},
                {2.0, -10.0, 10.0},
                {2.0, -10.0, 10.0},
                {2.0, -10.0, 10.0},
                {2.0, -10.0, 10.0},
                {2.0, -10.0, 10.0},
                {2.0, -10.0, 10.0},
                {2.0, -10.0, 10.0},
                {2.0, -10.0, 10.0},
                {2.0, -10.0, 10.0},
                {-1.0, 5.0, -5.0},
            }};
            break;

        // This run tests the effect of releasing the mass along the z-axis while it is
        // spinning about the z-axis. Because the propellant is still coming from the
        // x-axis, the net effect should be due to internal motion only, producing zero
        // force and a small positive torque about the z-axis.
        case 5:
            scenario.name = "ReleaseZAxisSpinningAboutZAxis";
            scenario.r_nozzle = {0.0, 0.0, 10.0};
            mass = {9.0, 8.0, 7.0, 6.0, 5.0, 4.0, 3.0, 2.0, 1.0, 0.0, 0.0};
            expected_pseudo_torque = {{
                {0.0, 0.0, 1.0},
                {0.0, 0.0, 1.0},
                {0.0, 0.0, 1.0},
                {0.0, 0.0, 1.0},
                {0.0, 0.0, 1.0},
                {0.0, 0.0, 1.0},
                {0.0, 0.0, 1.0},
                {0.0, 0.0, 1.0},
                {0.0, 0.0, 1.0},
                {0.0, 0.0, 1.0},
                {0.0, 0.0, -0.5},
            }};
            expected_pseudo_force = {{
                {0.0, 0.0, 0.0},
                {0.0, 0.0, 0.0},
                {0.0, 0.0, 0.0},
                {0.0, 0.0, 0.0},
                {0.0, 0.0, 0.0},
                {0.0, 0.0, 0.0},
                {0.0, 0.0, 0.0},
                {0.0, 0.0, 0.0},
                {0.0, 0.0, 0.0},
                {0.0, 0.0, 0.0},
                {0.0, 0.0, 0.0},
            }};
            break;

        // This run tests the effect of releasing the mass along the x-axis while it is
        // spinning about the x-axis, with the propellant also located on the x-axis.
        // The effect should be NULL.
        case 6:
            scenario.name = "ReleaseXAxisSpinningAboutXAxis";
            scenario.initial_ang_vel = {1.0, 0.0, 0.0};
            mass = {9.0, 8.0, 7.0, 6.0, 5.0, 4.0, 3.0, 2.0, 1.0, 0.0, 0.0};
            expected_pseudo_torque = {{}};
            expected_pseudo_force = {{}};
            break;

        // This run tests the effect of releasing the mass from a point in the y-z plane
        // relative to the propellant source while it is rotating on the z-axis.
        // This should produce a torque on all 3-axes.
        // Note - even though the mass-motion has no x-component, the original
        // propellant position has an x-component, so the nozzle has an x-position, so
        // the angular momentum of the released mass has an x-component, so there must
        // be an x-axis torque.
        case 7:
            scenario.name = "ReleaseYZAxesThreeAxisSpin";
            scenario.r_nozzle = {1.0, 5.0, 10.0};
            mass = {9.0, 8.0, 7.0, 6.0, 5.0, 4.0, 3.0, 2.0, 1.0, 0.0, 0.0};
            expected_pseudo_torque = {{
                {10.0, 50.0, -25.0},
                {10.0, 50.0, -25.0},
                {10.0, 50.0, -25.0},
                {10.0, 50.0, -25.0},
                {10.0, 50.0, -25.0},
                {10.0, 50.0, -25.0},
                {10.0, 50.0, -25.0},
                {10.0, 50.0, -25.0},
                {10.0, 50.0, -25.0},
                {10.0, 50.0, -25.0},
                {-5.0, -25.0, 12.5},
            }};
            expected_pseudo_force = {{
                {5.0, -1.0, 0.0},
                {5.0, -1.0, 0.0},
                {5.0, -1.0, 0.0},
                {5.0, -1.0, 0.0},
                {5.0, -1.0, 0.0},
                {5.0, -1.0, 0.0},
                {5.0, -1.0, 0.0},
                {5.0, -1.0, 0.0},
                {5.0, -1.0, 0.0},
                {5.0, -1.0, 0.0},
                {-2.5, 0.5, 0.0},
            }};
            break;

        // This run tests the effect of releasing mass at a variable rate along
        // the x-axis while it is spinning about the z-axis. Consequential torque
        // should be variable and about the z-axis only.
        case 8:
            scenario.name = "VariableMassRateRelease";
            mass = {10.0, 9.0, 7.0, 6.0, 5.0, 2.0, 1.0, 0.0, 0.0};
            expected_pseudo_torque = {{
                {0.0, 0.0, 0.0},
                {0.0, 0.0, -148.5},
                {0.0, 0.0, -247.5},
                {0.0, 0.0, -49.5},
                {0.0, 0.0, -99.0},
                {0.0, 0.0, -396.0},
                {0.0, 0.0, 0.0},
                {0.0, 0.0, -99.0},
                {0.0, 0.0, 49.5},
                {0.0, 0.0, 0.0},
                {0.0, 0.0, 0.0},
            }};
            expected_pseudo_force = {{
                {0.0, 0.0, 0.0},
                {0.0, -15.0, 0.0},
                {0.0, -25.0, 0.0},
                {0.0, -5.0, 0.0},
                {0.0, -10.0, 0.0},
                {0.0, -40.0, 0.0},
                {0.0, 0.0, 0.0},
                {0.0, -10.0, 0.0},
                {0.0, 5.0, 0.0},
                {0.0, 0.0, 0.0},
                {0.0, 0.0, 0.0},
            }};
            break;

        default:
            break;
    }

    for (std::size_t cycle = 0; cycle < num_cycles; ++cycle) {
        scenario.steps[cycle].expected_pseudo_force = expected_pseudo_force[cycle];
        scenario.steps[cycle].expected_pseudo_torque = expected_pseudo_torque[cycle];
        scenario.steps[cycle].mass = mass[cycle];
    }
    return scenario;
}

// Define the sweep tests.
INSTANTIATE_TEST_SUITE_P(
    UpdateSuite,
    MassDerivativeDynamicsSweepTest,
    testing::Values(
        make_scenario(1),
        make_scenario(2),
        make_scenario(3),
        make_scenario(4),
        make_scenario(5),
        make_scenario(6),
        make_scenario(7),
        make_scenario(8)
    ),
    [](const testing::TestParamInfo<Scenario>& test_info) {
        return test_info.param.name;
    });

}
