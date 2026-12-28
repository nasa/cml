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

#include "../include/constraint.hh"
#include "../include/constraint_set.hh"
#include <gtest/gtest.h>

namespace {

// Test stub which does nothing.
class ConstraintUnitTest : public cml::Constraint {
public:
    void update() override {}
};

// Test a regular update.
TEST(ConstraintSet, Update) {
    cml::ConstraintSet article;
    ConstraintUnitTest constraint1;
    ConstraintUnitTest constraint2;
    constraint1.name = "Constraint 1";
    constraint2.name = "Constraint 2";
    article.constraints.push_back(&constraint1);
    article.constraints.push_back(&constraint2);

    article.initialize();
    article.subscribe();
    EXPECT_TRUE(article.is_initialized());
    EXPECT_TRUE(article.is_active());
    EXPECT_FALSE(article.constraint_disabled(&constraint1));
    EXPECT_FALSE(article.constraint_disabled(&constraint2));

    // The dummy constraints have no logic to determine whether they're violated or not.
    // Inject conditions for 0, 1, and both constraints being violated.
    article.update();
    EXPECT_EQ(article.get_violated_constraints(), "");

    constraint1.violated = true;
    article.update();
    EXPECT_EQ(article.get_violated_constraints(), "Constraint 1");

    constraint1.violated = true;
    constraint2.violated = true;
    article.update();
    EXPECT_EQ(article.get_violated_constraints(), "Constraint 1, Constraint 2");
}

// Test an update where the constraint set is not active.
TEST(ConstraintSet, Inactive) {
    cml::ConstraintSet article;
    ConstraintUnitTest constraint1;
    ConstraintUnitTest constraint2;
    constraint1.name = "Constraint 1";
    constraint2.name = "Constraint 2";
    article.constraints.push_back(&constraint1);
    article.constraints.push_back(&constraint2);

    article.initialize();
    EXPECT_TRUE(article.is_initialized());
    EXPECT_FALSE(article.is_active());
    EXPECT_FALSE(article.constraint_disabled(&constraint1));
    EXPECT_FALSE(article.constraint_disabled(&constraint2));

    // Even though Constraint 1 is violated, it will not be reported since the set
    // is not active.
    constraint1.violated = true;
    article.update();
    EXPECT_EQ(article.get_violated_constraints(), "");
}

}
