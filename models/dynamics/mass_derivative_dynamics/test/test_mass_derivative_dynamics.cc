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
#include "jeod/models/dynamics/dyn_body/verif/mock/dyn_body_mock.hh"
#include "jeod/models/utils/math/include/matrix3x3.hh"
#include "jeod/models/utils/math/include/vector3.hh"
#include "jeod/models/utils/message/verif/mock/message_handler_mock.hh"
#include "mocks/cml/cml_message_mock.hh"
#include <array>
#include <cstddef>
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <ostream>
#include <memory>
#include <string>

namespace {
// Driver class which contains common setup variables and logic.
class MassDerivativeDynamicsUnitTest : public testing::Test {
public:
    // Mocks
    MockMessageHandler jeod_message_handler;
    std::unique_ptr<MockDynBody> dyn_body;

    // Configuration variables
    double inertia[3][3] {{1.0, 0.0, 0.0}, {0.0, 1.0, 0.0}, {0.0, 0.0, 1.0}};
    double r_nozzle[3] {10.0, 0.0, 0.0};
    double r_propellant[3] {1.0, 0.0, 0.0};

    // "Sim" variables
    double time {};
    double mass {1.0};

protected:
    void SetUp() override {
        EXPECT_CALL(jeod_message_handler, process_message).Times(testing::AnyNumber());
        dyn_body = std::make_unique<MockDynBody>();
        jeod::Vector3::initialize(dyn_body->mass.composite_properties.position);
        jeod::Matrix3x3::identity(dyn_body->mass.composite_properties.T_parent_this);
        jeod::Vector3::unit(2, dyn_body->composite_body.state.rot.ang_vel_this);
    }
};

// Test constructing the object with invalid arguments
TEST_F(MassDerivativeDynamicsUnitTest, InvalidConstruction) {
    using testing::_;
    using testing::HasSubstr;

    testing::StrictMock<CMLMessage::Mock> cml_message_mock;
    const double propellant_mass {};

    EXPECT_CALL(cml_message_mock,
        publish(CMLMessage::Fail, _, _, HasSubstr("The position vectors are NULL"))).Times(3);

    // Nozzle position is a null pointer.
    const MassDerivativeDynamics test1(time, propellant_mass, inertia, r_propellant, nullptr, *dyn_body);

    // Propellant position is a null pointer.
    const MassDerivativeDynamics test2(time, propellant_mass, inertia, nullptr, r_nozzle, *dyn_body);

    // Both positions are null pointers.
    const MassDerivativeDynamics test3(time, propellant_mass, inertia, nullptr, nullptr, *dyn_body);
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

// Fully parameterized scenario.
struct UpdateScenario {
    std::string name;
    std::array<double, 3> initial_ang_vel;
    double initial_mass;
    std::array<SweepStep, num_cycles> steps;
};

// Teach gtest how to print the scenario.
void PrintTo(const UpdateScenario& scenario, std::ostream* os) {
    *os << scenario.name;
}

class MassDerivativeDynamicsSweepTest :
    public MassDerivativeDynamicsUnitTest,
    public testing::WithParamInterface<UpdateScenario> {};

// Logic which runs each test.
TEST_P(MassDerivativeDynamicsSweepTest, Update) {
    using testing::DoubleNear;
    using testing::Pointwise;

    const UpdateScenario& scenario = GetParam();
    mass = scenario.initial_mass;
    jeod::Vector3::copy(scenario.initial_ang_vel.data(), dyn_body->composite_body.state.rot.ang_vel_this);

    MassDerivativeDynamics article(time, mass, inertia, r_propellant, r_nozzle, *dyn_body);
    article.subscribe();
    article.initialize();

    for (std::size_t cycle = 0; cycle < scenario.steps.size(); ++cycle) {
        const SweepStep& step = scenario.steps[cycle];
        time += 1.0;
        mass = step.mass;
        article.update();
        EXPECT_THAT(step.expected_pseudo_torque, Pointwise(DoubleNear(1e-12), article.pseudo_torque));
        EXPECT_THAT(step.expected_pseudo_force, Pointwise(DoubleNear(1e-12), article.pseudo_force));
    }
}

const UpdateScenario make_scenario(const std::size_t scenario_index) {
    std::array<double, num_cycles> mass {};
    std::array<std::array<double, 3>, num_cycles> expected_pseudo_force {};
    std::array<std::array<double, 3>, num_cycles> expected_pseudo_torque {};
    UpdateScenario scenario {};

    switch (scenario_index) {
        // This run tests the effect of releasing the mass along the x-axis while it is
        // spinning about the z-axis. Consequential torque should be about the z-axis.
        // The propellant CoM is offset from the vehicle CoM to ensure that the
        // propellant offset is accounted for. delta-Inertia ~ (10^2) - (1^2) = 99.
        case 1:
            scenario.name = "ReleaseXAxisSpinningAboutZAxis";
            scenario.initial_ang_vel = {0.0, 0.0, 1.0};
            scenario.initial_mass = 10.0;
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
        // test 0 delta-Inertia ~ (10^2) - (1^2) = 99.
        case 2:
            scenario.name = "ReleaseXAxisSpinningAboutYZAxes";
            scenario.initial_ang_vel = {0.0, 1.0, 1.0};
            scenario.initial_mass = 10.0;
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

        //// This run tests the effect of releasing the mass at a point with a slight
        //// y-axis offset from the x-axis while it is spinning about the z-axis.
        //// Because the mass motion is purely in the x-y plane and the angular velocity
        //// is along the z-axis, the torque should be oriented along the z-axis.
        //// delta-Inertia ~ ((10^2) + (2^2) - (1^2) = 103.
        //case 3:
        //    scenario.name = "ReleaseYOffsetSpinningAboutZAxis";
        //    scenario.initial_ang_vel = {10.0, 2.0, 1.0};
        //    scenario.initial_mass = 10.0;
        //    mass = {9.0, 8.0, 7.0, 6.0, 5.0, 4.0, 3.0, 2.0, 1.0, 0.0, 0.0};
        //    expected_pseudo_torque = {{
        //        {0.0, 0.0, -103.0},
        //        {0.0, 0.0, -103.0},
        //        {0.0, 0.0, -103.0},
        //        {0.0, 0.0, -103.0},
        //        {0.0, 0.0, -103.0},
        //        {0.0, 0.0, -103.0},
        //        {0.0, 0.0, -103.0},
        //        {0.0, 0.0, -103.0},
        //        {0.0, 0.0, -103.0},
        //        {0.0, 0.0, -103.0},
        //        {0.0, 0.0, 51.5},
        //    }};
        //    expected_pseudo_force = {{
        //        {2.0, -1.0, 0.0},
        //        {2.0, -1.0, 0.0},
        //        {2.0, -1.0, 0.0},
        //        {2.0, -1.0, 0.0},
        //        {2.0, -1.0, 0.0},
        //        {2.0, -1.0, 0.0},
        //        {2.0, -1.0, 0.0},
        //        {2.0, -1.0, 0.0},
        //        {2.0, -1.0, 0.0},
        //        {2.0, -1.0, 0.0},
        //        {-1.0, 5.0, 0.0},
        //    }};
        //    break;
//
        //case 4:
        //    scenario.name = "ReleaseXAxisSpinningAboutYZAxes";
        //    scenario.initial_ang_vel = {0.0, 1.0, 1.0};
        //    scenario.initial_mass = 10.0;
        //    mass = {9.0, 8.0, 7.0, 6.0, 5.0, 4.0, 3.0, 2.0, 1.0, 0.0, 0.0};
        //    expected_pseudo_torque = {{
        //        {0.0, -99.0, -99.0},
        //        {0.0, -99.0, -99.0},
        //        {0.0, -99.0, -99.0},
        //        {0.0, -99.0, -99.0},
        //        {0.0, -99.0, -99.0},
        //        {0.0, -99.0, -99.0},
        //        {0.0, -99.0, -99.0},
        //        {0.0, -99.0, -99.0},
        //        {0.0, -99.0, -99.0},
        //        {0.0, -99.0, -99.0},
        //        {0.0, 49.5, 49.5},
        //    }};
        //    expected_pseudo_force = {{
        //        {0.0, -10.0, 10.0},
        //        {0.0, -10.0, 10.0},
        //        {0.0, -10.0, 10.0},
        //        {0.0, -10.0, 10.0},
        //        {0.0, -10.0, 10.0},
        //        {0.0, -10.0, 10.0},
        //        {0.0, -10.0, 10.0},
        //        {0.0, -10.0, 10.0},
        //        {0.0, -10.0, 10.0},
        //        {0.0, -10.0, 10.0},
        //        {0.0, 5.0, -5.0},
        //    }};
        //    break;
//
        //case 5:
        //    scenario.name = "ReleaseXAxisSpinningAboutYZAxes";
        //    scenario.initial_ang_vel = {0.0, 1.0, 1.0};
        //    scenario.initial_mass = 10.0;
        //    mass = {9.0, 8.0, 7.0, 6.0, 5.0, 4.0, 3.0, 2.0, 1.0, 0.0, 0.0};
        //    expected_pseudo_torque = {{
        //        {0.0, -99.0, -99.0},
        //        {0.0, -99.0, -99.0},
        //        {0.0, -99.0, -99.0},
        //        {0.0, -99.0, -99.0},
        //        {0.0, -99.0, -99.0},
        //        {0.0, -99.0, -99.0},
        //        {0.0, -99.0, -99.0},
        //        {0.0, -99.0, -99.0},
        //        {0.0, -99.0, -99.0},
        //        {0.0, -99.0, -99.0},
        //        {0.0, 49.5, 49.5},
        //    }};
        //    expected_pseudo_force = {{
        //        {0.0, -10.0, 10.0},
        //        {0.0, -10.0, 10.0},
        //        {0.0, -10.0, 10.0},
        //        {0.0, -10.0, 10.0},
        //        {0.0, -10.0, 10.0},
        //        {0.0, -10.0, 10.0},
        //        {0.0, -10.0, 10.0},
        //        {0.0, -10.0, 10.0},
        //        {0.0, -10.0, 10.0},
        //        {0.0, -10.0, 10.0},
        //        {0.0, 5.0, -5.0},
        //    }};
        //    break;
//
        //case 6:
        //    scenario.name = "ReleaseXAxisSpinningAboutYZAxes";
        //    scenario.initial_ang_vel = {0.0, 1.0, 1.0};
        //    scenario.initial_mass = 10.0;
        //    mass = {9.0, 8.0, 7.0, 6.0, 5.0, 4.0, 3.0, 2.0, 1.0, 0.0, 0.0};
        //    expected_pseudo_torque = {{
        //        {0.0, -99.0, -99.0},
        //        {0.0, -99.0, -99.0},
        //        {0.0, -99.0, -99.0},
        //        {0.0, -99.0, -99.0},
        //        {0.0, -99.0, -99.0},
        //        {0.0, -99.0, -99.0},
        //        {0.0, -99.0, -99.0},
        //        {0.0, -99.0, -99.0},
        //        {0.0, -99.0, -99.0},
        //        {0.0, -99.0, -99.0},
        //        {0.0, 49.5, 49.5},
        //    }};
        //    expected_pseudo_force = {{
        //        {0.0, -10.0, 10.0},
        //        {0.0, -10.0, 10.0},
        //        {0.0, -10.0, 10.0},
        //        {0.0, -10.0, 10.0},
        //        {0.0, -10.0, 10.0},
        //        {0.0, -10.0, 10.0},
        //        {0.0, -10.0, 10.0},
        //        {0.0, -10.0, 10.0},
        //        {0.0, -10.0, 10.0},
        //        {0.0, -10.0, 10.0},
        //        {0.0, 5.0, -5.0},
        //    }};
        //    break;
//
        //case 7:
        //    scenario.name = "ReleaseXAxisSpinningAboutYZAxes";
        //    scenario.initial_ang_vel = {0.0, 1.0, 1.0};
        //    scenario.initial_mass = 10.0;
        //    mass = {9.0, 8.0, 7.0, 6.0, 5.0, 4.0, 3.0, 2.0, 1.0, 0.0, 0.0};
        //    expected_pseudo_torque = {{
        //        {0.0, -99.0, -99.0},
        //        {0.0, -99.0, -99.0},
        //        {0.0, -99.0, -99.0},
        //        {0.0, -99.0, -99.0},
        //        {0.0, -99.0, -99.0},
        //        {0.0, -99.0, -99.0},
        //        {0.0, -99.0, -99.0},
        //        {0.0, -99.0, -99.0},
        //        {0.0, -99.0, -99.0},
        //        {0.0, -99.0, -99.0},
        //        {0.0, 49.5, 49.5},
        //    }};
        //    expected_pseudo_force = {{
        //        {0.0, -10.0, 10.0},
        //        {0.0, -10.0, 10.0},
        //        {0.0, -10.0, 10.0},
        //        {0.0, -10.0, 10.0},
        //        {0.0, -10.0, 10.0},
        //        {0.0, -10.0, 10.0},
        //        {0.0, -10.0, 10.0},
        //        {0.0, -10.0, 10.0},
        //        {0.0, -10.0, 10.0},
        //        {0.0, -10.0, 10.0},
        //        {0.0, 5.0, -5.0},
        //    }};
        //    break;
//
        //case 8:
        //    scenario.name = "ReleaseXAxisSpinningAboutYZAxes";
        //    scenario.initial_ang_vel = {0.0, 1.0, 1.0};
        //    scenario.initial_mass = 10.0;
        //    mass = {9.0, 8.0, 7.0, 6.0, 5.0, 4.0, 3.0, 2.0, 1.0, 0.0, 0.0};
        //    expected_pseudo_torque = {{
        //        {0.0, -99.0, -99.0},
        //        {0.0, -99.0, -99.0},
        //        {0.0, -99.0, -99.0},
        //        {0.0, -99.0, -99.0},
        //        {0.0, -99.0, -99.0},
        //        {0.0, -99.0, -99.0},
        //        {0.0, -99.0, -99.0},
        //        {0.0, -99.0, -99.0},
        //        {0.0, -99.0, -99.0},
        //        {0.0, -99.0, -99.0},
        //        {0.0, 49.5, 49.5},
        //    }};
        //    expected_pseudo_force = {{
        //        {0.0, -10.0, 10.0},
        //        {0.0, -10.0, 10.0},
        //        {0.0, -10.0, 10.0},
        //        {0.0, -10.0, 10.0},
        //        {0.0, -10.0, 10.0},
        //        {0.0, -10.0, 10.0},
        //        {0.0, -10.0, 10.0},
        //        {0.0, -10.0, 10.0},
        //        {0.0, -10.0, 10.0},
        //        {0.0, -10.0, 10.0},
        //        {0.0, 5.0, -5.0},
        //    }};
        //    break;
//
        //case 8:
        //    scenario.name = "ReleaseXAxisSpinningAboutYZAxes";
        //    scenario.initial_ang_vel = {0.0, 1.0, 1.0};
        //    scenario.initial_mass = 10.0;
        //    mass = {9.0, 8.0, 7.0, 6.0, 5.0, 4.0, 3.0, 2.0, 1.0, 0.0, 0.0};
        //    expected_pseudo_torque = {{
        //        {0.0, -99.0, -99.0},
        //        {0.0, -99.0, -99.0},
        //        {0.0, -99.0, -99.0},
        //        {0.0, -99.0, -99.0},
        //        {0.0, -99.0, -99.0},
        //        {0.0, -99.0, -99.0},
        //        {0.0, -99.0, -99.0},
        //        {0.0, -99.0, -99.0},
        //        {0.0, -99.0, -99.0},
        //        {0.0, -99.0, -99.0},
        //        {0.0, 49.5, 49.5},
        //    }};
        //    expected_pseudo_force = {{
        //        {0.0, -10.0, 10.0},
        //        {0.0, -10.0, 10.0},
        //        {0.0, -10.0, 10.0},
        //        {0.0, -10.0, 10.0},
        //        {0.0, -10.0, 10.0},
        //        {0.0, -10.0, 10.0},
        //        {0.0, -10.0, 10.0},
        //        {0.0, -10.0, 10.0},
        //        {0.0, -10.0, 10.0},
        //        {0.0, -10.0, 10.0},
        //        {0.0, 5.0, -5.0},
        //    }};
        //    break;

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
    UpdateScenarios,
    MassDerivativeDynamicsSweepTest,
    testing::Values(
        make_scenario(1),
        make_scenario(2)
        //make_scenario(3),
        //make_scenario(4),
        //make_scenario(5),
        //make_scenario(6),
        //make_scenario(7),
        //make_scenario(8),
    ),
    [](const testing::TestParamInfo<UpdateScenario>& test_info) {
        return test_info.param.name;
    });

}
