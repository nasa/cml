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

#include "../include/math_utils.hh"
#include "mocks/cml/cml_message_mock.hh"

#include <cmath>
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <list>
#include <vector>

namespace {

// Test the is_near_equal function.
TEST(MathUtils, IsNearEqual) {
    // Double precision values.
    EXPECT_TRUE(cml::MathUtils::is_near_equal(3.45, 3.45));
    EXPECT_TRUE(cml::MathUtils::is_near_equal(1.0000000000000001, 1.0));
    EXPECT_FALSE(cml::MathUtils::is_near_equal(1.000000000000001, 1.0));
    EXPECT_FALSE(cml::MathUtils::is_near_equal(5.4321, 5.4322, 1.0));
    EXPECT_FALSE(cml::MathUtils::is_near_equal(5.4321, 5.4322, 1e7));
    EXPECT_TRUE(cml::MathUtils::is_near_equal(5.4321, 5.4322, 1e15));

    // Single precision values.
    EXPECT_TRUE(cml::MathUtils::is_near_equal(3.45f, 3.45f));
    EXPECT_TRUE(cml::MathUtils::is_near_equal(1.00000001f, 1.0f));
    EXPECT_FALSE(cml::MathUtils::is_near_equal(1.0000001f, 1.0f));
    EXPECT_FALSE(cml::MathUtils::is_near_equal(5.4321f, 5.4322f, 1.0f));
    EXPECT_TRUE(cml::MathUtils::is_near_equal(5.4321f, 5.4322f, 1e7f));
}

// Test the is_equal function.
TEST(MathUtils, IsEqual) {
    EXPECT_TRUE(cml::MathUtils::is_equal(3, 3));
    EXPECT_FALSE(cml::MathUtils::is_equal(3, 4));

    EXPECT_TRUE(cml::MathUtils::is_equal(true, true));
    EXPECT_FALSE(cml::MathUtils::is_equal(true, false));

    EXPECT_TRUE(cml::MathUtils::is_equal(3.45, 3.45));
    EXPECT_FALSE(cml::MathUtils::is_equal(3.45, 3.56));

    EXPECT_TRUE(cml::MathUtils::is_equal(3.45f, 3.45f));
    EXPECT_FALSE(cml::MathUtils::is_equal(3.45f, 3.56f));
}

// Test the is_within_range function. Note that this function is marked for
// deprecation soon and this test can be removed alongside it.
TEST(MathUtils, IsWithinRange) {
    using testing::_;
    using testing::HasSubstr;

    testing::StrictMock<cml::message::Mock> cml_message_mock;

    EXPECT_CALL(cml_message_mock,
        publish(cml::message::Inform, _, _, HasSubstr("Deprecated method")));
    EXPECT_TRUE(cml::MathUtils::is_within_range(3.45, 3.46, 0.01));
}

// Test the has_changed_from function.
TEST(MathUtils, HasChangedFrom) {
    EXPECT_TRUE(cml::MathUtils::has_changed_from(3.45, 4.56));
    EXPECT_TRUE(cml::MathUtils::has_changed_from(4.56, 3.45));
    EXPECT_FALSE(cml::MathUtils::has_changed_from(3.45, 3.45));

    EXPECT_TRUE(cml::MathUtils::has_changed_from(3.45f, 4.56f));
    EXPECT_TRUE(cml::MathUtils::has_changed_from(4.56f, 3.45f));
    EXPECT_FALSE(cml::MathUtils::has_changed_from(3.45f, 3.45f));
}

// Test the absolute tolerance comparison function.
TEST(MathUtils, IsWithinAbsoluteTolerance) {
    using testing::_;
    using testing::HasSubstr;

    testing::StrictMock<cml::message::Mock> cml_message_mock;

    // Nominal tests.
    EXPECT_TRUE(cml::MathUtils::is_within_abs_tolerance(3.45, 3.46, 0.01));
    EXPECT_FALSE(cml::MathUtils::is_within_abs_tolerance(3.45, 3.46, 0.0099));
    EXPECT_TRUE(cml::MathUtils::is_within_abs_tolerance(3, -2, 5));
    EXPECT_TRUE(cml::MathUtils::is_within_abs_tolerance(3U, 2U, 2U));
    EXPECT_FALSE(cml::MathUtils::is_within_abs_tolerance(-2.0f, -2.01f, 0.0099f));

    // Boolean cases.
    EXPECT_CALL(cml_message_mock,
        publish(cml::message::Error, _, _, HasSubstr("ambiguous interpretation"))).Times(5);
    EXPECT_TRUE(cml::MathUtils::is_within_abs_tolerance(true, true, true));
    EXPECT_TRUE(cml::MathUtils::is_within_abs_tolerance(true, true, false));
    EXPECT_FALSE(cml::MathUtils::is_within_abs_tolerance(true, false, false));
    EXPECT_TRUE(cml::MathUtils::is_within_abs_tolerance(false, false, true));
    EXPECT_TRUE(cml::MathUtils::is_within_abs_tolerance(false, false, false));

    // A negative absolute tolerance will emit an error.
    EXPECT_CALL(cml_message_mock,
        publish(cml::message::Error, _, _, HasSubstr("not well-defined when the tolerance is negative"))).Times(3);
    EXPECT_FALSE(cml::MathUtils::is_within_abs_tolerance(-2.0, -2.01, -1.0));
    EXPECT_FALSE(cml::MathUtils::is_within_abs_tolerance(-2.0f, -2.01f, -1.0f));
    EXPECT_FALSE(cml::MathUtils::is_within_abs_tolerance(-2, -3, -3));
}

// Test the relative tolerance comparison function.
TEST(MathUtils, IsWithinRelativeTolerance) {
    using testing::_;
    using testing::HasSubstr;

    testing::StrictMock<cml::message::Mock> cml_message_mock;

    // Nominal tests.
    EXPECT_TRUE(cml::MathUtils::is_within_rel_tolerance(1.65, 1.5, 0.1));
    EXPECT_FALSE(cml::MathUtils::is_within_rel_tolerance(1.65, 1.5, 0.09999));
    EXPECT_TRUE(cml::MathUtils::is_within_rel_tolerance(2, -2, 2.0));
    EXPECT_FALSE(cml::MathUtils::is_within_rel_tolerance(10U, 2U, 2.0));
    EXPECT_TRUE(cml::MathUtils::is_within_rel_tolerance(-1.65f, -1.5f, 0.1f));

    // Boolean tests.
    EXPECT_CALL(cml_message_mock,
        publish(cml::message::Error, _, _, HasSubstr("ambiguous interpretation"))).Times(5);
    EXPECT_TRUE(cml::MathUtils::is_within_rel_tolerance(true, true, true));
    EXPECT_TRUE(cml::MathUtils::is_within_rel_tolerance(true, true, false));
    EXPECT_FALSE(cml::MathUtils::is_within_rel_tolerance(true, false, false));
    EXPECT_TRUE(cml::MathUtils::is_within_rel_tolerance(false, false, true));
    EXPECT_TRUE(cml::MathUtils::is_within_rel_tolerance(false, false, false));

    // A negative relative tolerance will emit an error.
    EXPECT_CALL(cml_message_mock,
            publish(cml::message::Error, _, _, HasSubstr("not well-defined when the tolerance is negative"))).Times(3);
    EXPECT_FALSE(cml::MathUtils::is_within_rel_tolerance(-2.0, -2.01, -1.0));
    EXPECT_FALSE(cml::MathUtils::is_within_rel_tolerance(-2.0f, -2.01f, -1.0));
    EXPECT_FALSE(cml::MathUtils::is_within_rel_tolerance(-2, -3, -3.0));
}

// Test the function which returns the sign of the input value.
TEST(MathUtils, Sign) {
    EXPECT_EQ(cml::MathUtils::sign(-5.0), -1);
    EXPECT_EQ(cml::MathUtils::sign(-1.0f), -1);
    EXPECT_EQ(cml::MathUtils::sign(-10), -1);

    EXPECT_EQ(cml::MathUtils::sign(5.0), 1);
    EXPECT_EQ(cml::MathUtils::sign(1.0f), 1);
    EXPECT_EQ(cml::MathUtils::sign(10), 1);

    EXPECT_EQ(cml::MathUtils::sign(0.0), 0);
    EXPECT_EQ(cml::MathUtils::sign(-0.0), 0);
    EXPECT_EQ(cml::MathUtils::sign(-0.0f), 0);
    EXPECT_EQ(cml::MathUtils::sign(0), 0);
}

// Test the polynomial evaluation math.
TEST(MathUtils, Polynomial) {
    using testing::_;
    using testing::HasSubstr;

    // Floating point comparison tolerance.
    constexpr double tolerance = 1e-12;

    // Nominal case: y = 5x^2 + 4x + 3, y(2) = 31
    {
        const std::vector coeffs {3.0, 4.0, 5.0};
        EXPECT_NEAR(cml::MathUtils::polynomial(2.0, coeffs), 31.0, tolerance);
    }

    // Overflow case, use fallback value.
    {
        cml::message::Mock cml_message_mock;
        EXPECT_CALL(cml_message_mock,
            publish(cml::message::Warning, _, _, HasSubstr("The polynomial sum is overflow")));

        const std::vector coeffs {3.0, 4.0, 5.0};
        EXPECT_NEAR(cml::MathUtils::polynomial(1e308, coeffs, 75.7575), 75.7575, tolerance);
    }

    // Test evaluation at a very small value.
    {
        const std::vector coeffs {0.0, 4.0, 5.0};
        EXPECT_NEAR(cml::MathUtils::polynomial(-1e-308, coeffs), -4e-308, tolerance);
    }

    // Higher order polynomial.
    {
        const std::vector coeffs {0.0, 4.0, 5.0, -1.0, -1.0};
        EXPECT_NEAR(cml::MathUtils::polynomial(-2.0, coeffs), 4.0, tolerance);
    }

    // Overflow case with failure enabled.
    {
        cml::message::Mock cml_message_mock;
        EXPECT_CALL(cml_message_mock,
            publish(cml::message::Fail, _, _, HasSubstr("The polynomial sum is overflow")));

        const std::vector coeffs {5.0, 4.0, 3.0};
        EXPECT_NEAR(cml::MathUtils::polynomial(1e308, coeffs, 0.0, true), 0.0, tolerance);
    }
}

// Test the backwards difference function.
TEST(MathUtils, BackwardDifference) {
    using testing::_;
    using testing::HasSubstr;
    testing::StrictMock<cml::message::Mock> cml_message_mock;

    // Floating point comparison tolerance.
    constexpr double tolerance = 1e-12;

    std::list<double> history;

    EXPECT_CALL(cml_message_mock,
        publish(cml::message::Error, _, _, HasSubstr("there is no history for this variable")));
    EXPECT_EQ(cml::MathUtils::compute_backward_difference(history), 0.0);

    // History = [436]
    history.push_back(436.0);
    EXPECT_EQ(cml::MathUtils::compute_backward_difference(history), 0.0);

    // History = [436, 217]
    history.push_back(217.0);
    EXPECT_NEAR(cml::MathUtils::compute_backward_difference(history), 219.0, tolerance);

    // History = [436, 217, 88]
    history.push_back(88.0);
    EXPECT_NEAR(cml::MathUtils::compute_backward_difference(history), 264.0, tolerance);

    // History = [436, 217, 88, 25]
    history.push_back(25.0);
    EXPECT_NEAR(cml::MathUtils::compute_backward_difference(history), 272.0, tolerance);

    // History = [436, 217, 88, 25, -4]
    history.push_back(-4.0);
    EXPECT_NEAR(cml::MathUtils::compute_backward_difference(history), 270.0, tolerance);

    // History = [436, 217, 88, 25, -4, 999999]
    // History is too long so the final large number will have no effect.
    history.push_back(999999.0);
    EXPECT_NEAR(cml::MathUtils::compute_backward_difference(history), 270.0, tolerance);
}

// Test the unit vector derivative function.
TEST(MathUtils, UnitVectorDerivative) {
    using testing::_;
    using testing::DoubleNear;
    using testing::HasSubstr;
    using testing::Pointwise;

    // Floating point comparison tolerance.
    constexpr double tolerance = 1e-12;

    testing::StrictMock<cml::message::Mock> cml_message_mock;

    double unit_vector_derivative[3] {};

    // Case 1
    {
        constexpr double vector[3] {};
        constexpr double derivative[3] {};

        EXPECT_CALL(cml_message_mock,
            publish(cml::message::Error, _, _, HasSubstr("A unit vector is not defined for a zero vector")));
        cml::MathUtils::compute_unit_vector_derivative(vector, derivative, unit_vector_derivative);
        EXPECT_THAT(unit_vector_derivative, Pointwise(DoubleNear(tolerance), {0.0, 0.0, 0.0}));
    }

    // Case 2
    {
        constexpr double vector[3] {};
        constexpr double derivative[3] {3.0, 4.0, 0.0};

        EXPECT_CALL(cml_message_mock,
            publish(cml::message::Error, _, _, HasSubstr("A unit vector is not defined for a zero vector")));
        cml::MathUtils::compute_unit_vector_derivative(vector, derivative, unit_vector_derivative);
        EXPECT_THAT(unit_vector_derivative, Pointwise(DoubleNear(tolerance), {0.6, 0.8, 0.0}));
    }

    // Case 3
    {
        constexpr double vector[3] {0.0, 0.0, 1.0};
        constexpr double derivative[3] {0.0, 0.0, 1.0};

        cml::MathUtils::compute_unit_vector_derivative(vector, derivative, unit_vector_derivative);
        EXPECT_THAT(unit_vector_derivative, Pointwise(DoubleNear(tolerance), {0.0, 0.0, 0.0}));
    }

    // Case 4
    {
        constexpr double vector[3] {0.0, 0.0, 1.0};
        constexpr double derivative[3] {0.0, 1.0, 0.0};

        cml::MathUtils::compute_unit_vector_derivative(vector, derivative, unit_vector_derivative);
        EXPECT_THAT(unit_vector_derivative, Pointwise(DoubleNear(tolerance), {0.0, 1.0, 0.0}));
    }

    // Case 5
    {
        constexpr double vector[3] {0.0, 0.0, 1.0};
        constexpr double derivative[3] {0.0, 5.0, 0.0};

        cml::MathUtils::compute_unit_vector_derivative(vector, derivative, unit_vector_derivative);
        EXPECT_THAT(unit_vector_derivative, Pointwise(DoubleNear(tolerance), {0.0, 5.0, 0.0}));
    }

    // Case 6
    {
        constexpr double vector[3] {0.0, 0.0, 5.0};
        constexpr double derivative[3] {0.0, 5.0, 0.0};

        cml::MathUtils::compute_unit_vector_derivative(vector, derivative, unit_vector_derivative);
        EXPECT_THAT(unit_vector_derivative, Pointwise(DoubleNear(tolerance), {0.0, 1.0, 0.0}));
    }

    // Case 7
    {
        constexpr double vector[3] {1.0, 1.0, 0.0};
        constexpr double derivative[3] {0.0, 0.0, 2.0};

        cml::MathUtils::compute_unit_vector_derivative(vector, derivative, unit_vector_derivative);
        EXPECT_THAT(unit_vector_derivative, Pointwise(DoubleNear(tolerance), {0.0, 0.0, std::sqrt(2.0)}));
    }

    // Case 8
    {
        constexpr double vector[3] {1.0, 1.0, 0.0};
        constexpr double derivative[3] {0.0, 2.0, 2.0};

        cml::MathUtils::compute_unit_vector_derivative(vector, derivative, unit_vector_derivative);
        const double inv_sqrt2 = 1.0 / std::sqrt(2.0);
        EXPECT_THAT(unit_vector_derivative, Pointwise(DoubleNear(tolerance), {-inv_sqrt2, inv_sqrt2, 2.0 * inv_sqrt2}));
    }

    // Case 9
    {
        constexpr double vector[3] {1.0, 2.0, 3.0};
        constexpr double derivative[3] {3.0, 2.0, 1.0};

        cml::MathUtils::compute_unit_vector_derivative(vector, derivative, unit_vector_derivative);
        const double factor = 2.0 * std::sqrt(2.0) / (7.0 * std::sqrt(7.0));
        EXPECT_THAT(unit_vector_derivative, Pointwise(DoubleNear(tolerance), {factor * 4.0, factor, -factor * 2.0}));
    }

    // Case 10
    {
        constexpr double vector[3] {1.0, 2.0, 3.0};
        constexpr double derivative[3] {6.0, 4.0, 2.0};

        cml::MathUtils::compute_unit_vector_derivative(vector, derivative, unit_vector_derivative);
        const double factor = 4.0 * std::sqrt(2.0) / (7.0 * std::sqrt(7.0));
        EXPECT_THAT(unit_vector_derivative, Pointwise(DoubleNear(tolerance), {factor * 4.0, factor, -factor * 2.0}));
    }

    // Case 11
    {
        constexpr double vector[3] {4.0, 8.0, 12.0};
        constexpr double derivative[3] {6.0, 4.0, 2.0};

        cml::MathUtils::compute_unit_vector_derivative(vector, derivative, unit_vector_derivative);
        const double factor = std::sqrt(2.0) / (7.0 * std::sqrt(7.0));
        EXPECT_THAT(unit_vector_derivative, Pointwise(DoubleNear(tolerance), {factor * 4.0, factor, -factor * 2.0}));
    }
}

}
