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
#include "../include/boresight.hh"
#include "jeod/models/dynamics/dyn_body/verif/mock/dyn_body_mock.hh"
#include "jeod/models/dynamics/dyn_manager/verif/mock/dyn_manager_mock.hh"
#include "jeod/models/dynamics/mass/include/mass_point_init.hh"
#include "jeod/models/utils/message/verif/mock/message_handler_mock.hh"
#include "jeod/models/utils/sim_interface/verif/mock/memory_interface_mock.hh"
#include "jeod/models/utils/sim_interface/verif/mock/simulation_interface_mock.hh"
#include "mocks/cml/cml_message_mock.hh"

#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <memory>

namespace {

// Expose a dyn_manager setter for testing. JEOD does this in their tests as well.
class TestDynBody : public MockDynBody {
public:
    void set_dyn_manager(jeod::BaseDynManager& manager) const {
        dyn_manager = &manager;
    }
};

// Test driver which sets up a minimal JEOD test environment, providing a source and
// target body as well as JEOD mocks to attach mass points.
class BoresightUnitTest : public testing::Test {
public:
    // JEOD Mocks
    // Most of these are unique pointers so we can construct them after explicitly
    // ignoring JEOD memory manager warnings. It just makes the output more clean.
    MockMessageHandler jeod_message_handler;
    std::unique_ptr<MockJeodMemoryInterface> jeod_memory_interface;
    std::unique_ptr<MockJeodSimulationInterface> jeod_simulation_interface;
    std::unique_ptr<jeod::JeodMemoryManager> jeod_memory_manager;
    std::unique_ptr<MockDynManager> dyn_manager;

    // Test support objects
    std::unique_ptr<TestDynBody> source_body;
    std::unique_ptr<TestDynBody> target_body;

protected:
    // Run at the top of every test.
    void SetUp() override {
        using testing::AnyNumber;

        EXPECT_CALL(jeod_message_handler, process_message).Times(AnyNumber());
        jeod_memory_interface = std::make_unique<MockJeodMemoryInterface>();
        jeod_simulation_interface = std::make_unique<MockJeodSimulationInterface>(*jeod_memory_interface);
        jeod_memory_manager = std::make_unique<jeod::JeodMemoryManager>(*jeod_memory_interface);
        dyn_manager = std::make_unique<MockDynManager>();

        source_body = std::make_unique<TestDynBody>();
        target_body = std::make_unique<TestDynBody>();
        source_body->set_name("Source");
        target_body->set_name("Target");

        EXPECT_CALL(jeod_message_handler, process_message).Times(AnyNumber());
        source_body->set_dyn_manager(*dyn_manager);
        target_body->set_dyn_manager(*dyn_manager);

        jeod::MassPointInit source_point_init;
        source_point_init.set_name("Source Point");
        source_point_init.position[0] = 1.0;
        source_point_init.position[1] = 0.0;
        source_point_init.position[2] = 0.0;
        add_body_point(*source_body, source_point_init);

        jeod::MassPointInit target_point_init;
        target_point_init.set_name("Target Point");
        target_point_init.position[0] = 0.0;
        target_point_init.position[1] = 2.0;
        target_point_init.position[2] = 0.0;
        add_body_point(*target_body, target_point_init);
    }

    // Common interface for adding a mass point to a body.
    void add_body_point(TestDynBody& body, const jeod::MassPointInit& mass_point) const {
        using testing::_;
        using testing::Return;

        EXPECT_CALL(*dyn_manager, is_dyn_body_registered(&body)).WillRepeatedly(Return(true));
        EXPECT_CALL(*dyn_manager, add_ref_frame(_)).Times(1);
        body.add_mass_point(mass_point);
        EXPECT_NE(body.find_vehicle_point(mass_point.name), nullptr);
    }
};

// Test the Boresight constructors
TEST(Boresight, Construction) {
    const Boresight no_arguments;
    EXPECT_EQ(no_arguments.subscribe_name, "Boresight: ");

    const Boresight name_input("test article");
    EXPECT_EQ(name_input.subscribe_name, "Boresight: test article: ");
}

// Test calling the no-argument initialize() method.
TEST(Boresight, InitializeNoArguments) {
    using testing::_;
    using testing::HasSubstr;

    testing::StrictMock<CMLMessage::Mock> cml_message_mock;

    EXPECT_CALL(cml_message_mock,
        publish(CMLMessage::Fail, _, _, HasSubstr("Initialization failed")));
    Boresight article;
    article.initialize();
    EXPECT_FALSE(article.is_initialized());
}

// Attempt to initialize the boresight while the model is disabled.
TEST_F(BoresightUnitTest, InitializeWhileDisabled) {
    Boresight article;
    article.disable();
    EXPECT_FALSE(article.is_enabled());

    // Initialization with reference frames.
    article.initialize(source_body->composite_body, target_body->composite_body);
    EXPECT_FALSE(article.is_initialized());

    // Initialization with source point
    article.initialize(*source_body, target_body->composite_body, "Source Point");
    EXPECT_FALSE(article.is_initialized());

    // Initialization with target point
    article.initialize(source_body->composite_body, *target_body, "Target Point");
    EXPECT_FALSE(article.is_initialized());

    // Initialization with target and source points
    article.initialize(*source_body, *target_body, "Source Point", "Target Point");
    EXPECT_FALSE(article.is_initialized());
}

// Initialize the model with two reference frames
TEST_F(BoresightUnitTest, InitializeWithFrames) {
    Boresight article;
    article.initialize(source_body->composite_body, target_body->composite_body);
    EXPECT_EQ(article.get_source(), &source_body->composite_body);
    EXPECT_EQ(article.get_target(), &target_body->composite_body);

    article.subscribe();
    EXPECT_TRUE(article.is_initialized());
    EXPECT_TRUE(article.is_active());
}

// Initialize the model with a source point and a target reference frame.
TEST_F(BoresightUnitTest, InitializeWithSourcePoint) {
    // Case 1: Point name provided.
    {
        Boresight article;
        article.initialize(*source_body, target_body->composite_body, "Source Point");
        const auto* expected_source_point = source_body->find_vehicle_point("Source Point");
        EXPECT_NE(expected_source_point, nullptr);
        EXPECT_EQ(article.get_source(), expected_source_point);
        EXPECT_EQ(article.get_target(), &target_body->composite_body);

        article.subscribe();
        EXPECT_TRUE(article.is_initialized());
        EXPECT_TRUE(article.is_active());
    }

    // Case 2: Point name not provided. Composite body used.
    {
        Boresight article;
        article.initialize(*source_body, target_body->composite_body);
        EXPECT_EQ(article.get_source(), &source_body->composite_body);
        EXPECT_EQ(article.get_target(), &target_body->composite_body);

        article.subscribe();
        EXPECT_TRUE(article.is_initialized());
        EXPECT_TRUE(article.is_active());
    }
}

// Initialize the model with a source reference frame and target point.
TEST_F(BoresightUnitTest, InitializeWithTargetPoint) {
    // Case 1: Point name provided.
    {
        Boresight article;
        article.initialize(source_body->composite_body, *target_body, "Target Point");
        const auto* expected_target_point = target_body->find_vehicle_point("Target Point");
        EXPECT_NE(expected_target_point, nullptr);
        EXPECT_EQ(article.get_source(), &source_body->composite_body);
        EXPECT_EQ(article.get_target(), expected_target_point);

        article.subscribe();
        EXPECT_TRUE(article.is_initialized());
        EXPECT_TRUE(article.is_active());
    }

    // Case 2: Point name not provided. Composite body used.
    {
        Boresight article;
        article.initialize(source_body->composite_body, *target_body);
        EXPECT_EQ(article.get_source(), &source_body->composite_body);
        EXPECT_EQ(article.get_target(), &target_body->composite_body);

        article.subscribe();
        EXPECT_TRUE(article.is_initialized());
        EXPECT_TRUE(article.is_active());
    }
}

// Initialize the model with a source point and target point.
TEST_F(BoresightUnitTest, InitializeWithSourceAndTargetPoints) {
    // Case 1: Point names provided.
    {
        Boresight article;
        article.initialize(*source_body, *target_body, "Source Point", "Target Point");
        const auto* expected_source_point = source_body->find_vehicle_point("Source Point");
        const auto* expected_target_point = target_body->find_vehicle_point("Target Point");
        EXPECT_NE(expected_source_point, nullptr);
        EXPECT_NE(expected_target_point, nullptr);
        EXPECT_EQ(article.get_source(), expected_source_point);
        EXPECT_EQ(article.get_target(), expected_target_point);

        article.subscribe();
        EXPECT_TRUE(article.is_initialized());
        EXPECT_TRUE(article.is_active());
    }

    // Case 2: Point names not provided. Composite bodies used.
    {
        Boresight article;
        article.initialize(*source_body, *target_body);
        EXPECT_EQ(article.get_source(), &source_body->composite_body);
        EXPECT_EQ(article.get_target(), &target_body->composite_body);

        article.subscribe();
        EXPECT_TRUE(article.is_initialized());
        EXPECT_TRUE(article.is_active());
    }
}

}
