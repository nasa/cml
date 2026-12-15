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

#include "../include/ellipsoid_intersection.hh"

#include <array>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

namespace {

// Test several updates of the ellipsoid intersection model.
TEST(EllipsoidIntersection, Update) {
    using testing::DoubleNear;
    using testing::Pointwise;

    // Floating point comparison tolerance.
    constexpr double tolerance = 1e-12;

    // Case 1
    {
        constexpr double source_point[3] {5.0, 0.0, 0.0};
        constexpr double target_point[3] {-5.0, 0.0, 0.0};

        cml::EllipsoidIntersection article(source_point, target_point, 2.0, 3.0, 4.0);
        const bool intersection = article.update();
        EXPECT_TRUE(intersection);
        EXPECT_THAT(article.root1, Pointwise(DoubleNear(tolerance), {2.0, 0.0, 0.0}));
        EXPECT_THAT(article.root2, Pointwise(DoubleNear(tolerance), {-2.0, 0.0, 0.0}));
        EXPECT_NEAR(article.get_scaled_root1(), 0.3, tolerance);
        EXPECT_NEAR(article.get_scaled_root2(), 0.7, tolerance);
    }

    // Case 2
    {
        constexpr double source_point[3] {0.0, 5.0, 0.0};
        constexpr double target_point[3] {0.0, -5.0, 0.0};

        cml::EllipsoidIntersection article(source_point, target_point, 2.0, 3.0, 4.0);
        const bool intersection = article.update();
        EXPECT_TRUE(intersection);
        EXPECT_THAT(article.root1, Pointwise(DoubleNear(tolerance), {0.0, 3.0, 0.0}));
        EXPECT_THAT(article.root2, Pointwise(DoubleNear(tolerance), {0.0, -3.0, 0.0}));
        EXPECT_NEAR(article.get_scaled_root1(), 0.2, tolerance);
        EXPECT_NEAR(article.get_scaled_root2(), 0.8, tolerance);
    }

    // Case 3
    {
        constexpr double source_point[3] {0.0, 0.0, 5.0};
        constexpr double target_point[3] {0.0, 0.0, -5.0};

        cml::EllipsoidIntersection article(source_point, target_point, 2.0, 3.0, 4.0);
        const bool intersection = article.update();
        EXPECT_TRUE(intersection);
        EXPECT_THAT(article.root1, Pointwise(DoubleNear(tolerance), {0.0, 0.0, 4.0}));
        EXPECT_THAT(article.root2, Pointwise(DoubleNear(tolerance), {0.0, 0.0, -4.0}));
        EXPECT_NEAR(article.get_scaled_root1(), 0.1, tolerance);
        EXPECT_NEAR(article.get_scaled_root2(), 0.9, tolerance);
    }

    // Case 4
    {
        constexpr double source_point[3] {-1.0, 0.0, 4.0};
        constexpr double target_point[3] {1.0, 0.0, 4.0};

        cml::EllipsoidIntersection article(source_point, target_point, 2.0, 3.0, 4.0);
        const bool intersection = article.update();
        EXPECT_TRUE(intersection);
        EXPECT_THAT(article.root1, Pointwise(DoubleNear(tolerance), {0.0, 0.0, 4.0}));
        EXPECT_THAT(article.root2, Pointwise(DoubleNear(tolerance), {0.0, 0.0, 4.0}));
        EXPECT_NEAR(article.get_scaled_root1(), 0.5, tolerance);
        EXPECT_NEAR(article.get_scaled_root2(), 0.5, tolerance);
    }

    // Case 5
    {
        constexpr double source_point[3] {1.0, 1.0, 1.0};
        constexpr double target_point[3] {0.0, 0.0, 1.0};

        cml::EllipsoidIntersection article(source_point, target_point, 2.0, 3.0, 4.0);
        const bool intersection = article.update();
        EXPECT_TRUE(intersection);
        EXPECT_THAT(article.root1, Pointwise(DoubleNear(tolerance), {1.611258466588724, 1.611258466588724, 1.0}));
        EXPECT_THAT(article.root2, Pointwise(DoubleNear(tolerance), {-1.611258466588724, -1.611258466588724, 1.0}));
        EXPECT_NEAR(article.get_scaled_root1(), -0.61125846658872407, tolerance);
        EXPECT_NEAR(article.get_scaled_root2(), 2.611258466588724, tolerance);
    }

    // Case 6
    {
        constexpr double source_point[3] {1.5, 2.5, 0.0};
        constexpr double target_point[3] {1.5, 2.5, 1.0};

        cml::EllipsoidIntersection article(source_point, target_point, 2.0, 3.0, 4.0);
        const bool intersection = article.update(false);
        EXPECT_FALSE(intersection);
    }
}

}
