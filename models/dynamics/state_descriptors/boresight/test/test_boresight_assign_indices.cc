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
#include "mocks/cml/cml_message_mock.hh"
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <ostream>
#include <string>

namespace {

// Wrapper struct allowing a raw C-style array to be copyable for Google Test parameters
struct AxisIndices {
    Boresight::AxisIndex values[3];
};

// Helper function to convert an individual axis enum to a valid name string
std::string AxisToString(const Boresight::AxisIndex axis) {
    switch (axis) {
        case Boresight::X_AXIS:     return "X";
        case Boresight::Y_AXIS:     return "Y";
        case Boresight::Z_AXIS:     return "Z";
        case Boresight::NEG_X_AXIS: return "NegX";
        case Boresight::NEG_Y_AXIS: return "NegY";
        case Boresight::NEG_Z_AXIS: return "NegZ";
        default:                    return "Invalid_" + std::to_string(axis);
    }
}

// Custom name generator for Google Test test cases
struct AxisIndicesToString {
    std::string operator()(const testing::TestParamInfo<AxisIndices>& info) const {
        return AxisToString(info.param.values[0]) + "_" +
               AxisToString(info.param.values[1]) + "_" +
               AxisToString(info.param.values[2]);
    }
};

// Also define PrintTo so Google Test assertions print human-readable output on failure
[[maybe_unused]] void PrintTo(const AxisIndices& indices, std::ostream* os) {
    *os << "{" << AxisToString(indices.values[0]) << ", "
               << AxisToString(indices.values[1]) << ", "
               << AxisToString(indices.values[2]) << "}";
}

// ============================================================================
// 1. Out-of-Range Index Tests
// ============================================================================

class BoresightOutOfRangeTest : public testing::TestWithParam<int> {};

TEST_P(BoresightOutOfRangeTest, AssignIndicesOutOfRange) {
    using testing::_;
    using testing::HasSubstr;

    testing::StrictMock<CMLMessage::Mock> cml_message_mock;
    Boresight article;

    EXPECT_CALL(cml_message_mock,
        publish(CMLMessage::Error, _, _, HasSubstr("Boresight axis index assignment INVALID INDEX")));

    // Assign axis indices with the parameterized out-of-range value
    article.assign_indices(
        Boresight::Y_AXIS,
        Boresight::Z_AXIS,
        static_cast<Boresight::AxisIndex>(GetParam()));

    EXPECT_FALSE(article.is_enabled());
}

INSTANTIATE_TEST_SUITE_P(
    OutOfRangeIndices,
    BoresightOutOfRangeTest,
    testing::Values(0, -4, -5, 4, 1000)
);

// ============================================================================
// 2. Repeated Axes Tests
// ============================================================================

class BoresightRepeatedAxesTest : public testing::TestWithParam<AxisIndices> {};

TEST_P(BoresightRepeatedAxesTest, AssignIndicesRepeatedAxes) {
    using testing::_;
    using testing::HasSubstr;

    testing::StrictMock<CMLMessage::Mock> cml_message_mock;
    Boresight article;

    const auto& param = GetParam();

    EXPECT_CALL(cml_message_mock,
        publish(CMLMessage::Error, _, _, HasSubstr("Boresight axis index assignment DUPLICATE INDEX")));

    // Passes const Boresight::AxisIndex (&)[3] to assign_indices
    article.assign_indices(param.values);
    EXPECT_FALSE(article.is_enabled());
}

INSTANTIATE_TEST_SUITE_P(
    DuplicateIndexCombinations,
    BoresightRepeatedAxesTest,
    testing::Values(
        AxisIndices{{Boresight::X_AXIS,     Boresight::Y_AXIS,     Boresight::NEG_X_AXIS}},
        AxisIndices{{Boresight::X_AXIS,     Boresight::Y_AXIS,     Boresight::Y_AXIS}},
        AxisIndices{{Boresight::NEG_Z_AXIS, Boresight::Z_AXIS,     Boresight::NEG_X_AXIS}},
        AxisIndices{{Boresight::NEG_X_AXIS, Boresight::NEG_Y_AXIS, Boresight::X_AXIS}},
        AxisIndices{{Boresight::Z_AXIS,     Boresight::Y_AXIS,     Boresight::Z_AXIS}}
    ),
    AxisIndicesToString()
);

// ============================================================================
// 3. Left-Handed Basis Tests
// ============================================================================

class BoresightLeftHandedBasisTest : public testing::TestWithParam<AxisIndices> {};

TEST_P(BoresightLeftHandedBasisTest, LeftHandedAxisIndices) {
    using testing::_;
    using testing::HasSubstr;

    testing::StrictMock<CMLMessage::Mock> cml_message_mock;
    Boresight article;

    const auto& param = GetParam();

    EXPECT_CALL(cml_message_mock,
        publish(CMLMessage::Warning, _, _, HasSubstr("Boresight axis index assignment received a left-handed basis")));

    // Passes const Boresight::AxisIndex (&)[3] to assign_indices
    article.assign_indices(param.values);
}

INSTANTIATE_TEST_SUITE_P(
    LeftHandedCombinations,
    BoresightLeftHandedBasisTest,
    testing::Values(
        // X, Y, Z ordering (odd number of negatives -> det = -1)
        AxisIndices{{Boresight::X_AXIS,     Boresight::NEG_Y_AXIS, Boresight::Z_AXIS}},
        AxisIndices{{Boresight::X_AXIS,     Boresight::Y_AXIS,     Boresight::NEG_Z_AXIS}},
        AxisIndices{{Boresight::NEG_X_AXIS, Boresight::Y_AXIS,     Boresight::Z_AXIS}},
        AxisIndices{{Boresight::NEG_X_AXIS, Boresight::NEG_Y_AXIS, Boresight::NEG_Z_AXIS}},

        // X, Z, Y ordering (even number of negatives -> det = -1)
        AxisIndices{{Boresight::X_AXIS,     Boresight::Z_AXIS,     Boresight::Y_AXIS}},
        AxisIndices{{Boresight::X_AXIS,     Boresight::NEG_Z_AXIS, Boresight::NEG_Y_AXIS}},
        AxisIndices{{Boresight::NEG_X_AXIS, Boresight::Z_AXIS,     Boresight::NEG_Y_AXIS}},
        AxisIndices{{Boresight::NEG_X_AXIS, Boresight::NEG_Z_AXIS, Boresight::Y_AXIS}},

        // Y, X, Z ordering (even number of negatives -> det = -1)
        AxisIndices{{Boresight::Y_AXIS,     Boresight::X_AXIS,     Boresight::Z_AXIS}},
        AxisIndices{{Boresight::Y_AXIS,     Boresight::NEG_X_AXIS, Boresight::NEG_Z_AXIS}},
        AxisIndices{{Boresight::NEG_Y_AXIS, Boresight::X_AXIS,     Boresight::NEG_Z_AXIS}},
        AxisIndices{{Boresight::NEG_Y_AXIS, Boresight::NEG_X_AXIS, Boresight::Z_AXIS}},

        // Y, Z, X ordering (odd number of negatives -> det = -1)
        AxisIndices{{Boresight::Y_AXIS,     Boresight::Z_AXIS,     Boresight::NEG_X_AXIS}},
        AxisIndices{{Boresight::Y_AXIS,     Boresight::NEG_Z_AXIS, Boresight::X_AXIS}},
        AxisIndices{{Boresight::NEG_Y_AXIS, Boresight::Z_AXIS,     Boresight::X_AXIS}},
        AxisIndices{{Boresight::NEG_Y_AXIS, Boresight::NEG_Z_AXIS, Boresight::NEG_X_AXIS}},

        // Z, X, Y ordering (odd number of negatives -> det = -1)
        AxisIndices{{Boresight::Z_AXIS,     Boresight::X_AXIS,     Boresight::NEG_Y_AXIS}},
        AxisIndices{{Boresight::Z_AXIS,     Boresight::NEG_X_AXIS, Boresight::Y_AXIS}},
        AxisIndices{{Boresight::NEG_Z_AXIS, Boresight::X_AXIS,     Boresight::Y_AXIS}},
        AxisIndices{{Boresight::NEG_Z_AXIS, Boresight::NEG_X_AXIS, Boresight::NEG_Y_AXIS}},

        // Z, Y, X ordering (even number of negatives -> det = -1)
        AxisIndices{{Boresight::Z_AXIS,     Boresight::Y_AXIS,     Boresight::X_AXIS}},
        AxisIndices{{Boresight::Z_AXIS,     Boresight::NEG_Y_AXIS, Boresight::NEG_X_AXIS}},
        AxisIndices{{Boresight::NEG_Z_AXIS, Boresight::Y_AXIS,     Boresight::NEG_X_AXIS}},
        AxisIndices{{Boresight::NEG_Z_AXIS, Boresight::NEG_Y_AXIS, Boresight::X_AXIS}}
    ),
    AxisIndicesToString()
);

// ============================================================================
// 4. Valid Axis Indices Tests
// ============================================================================

class BoresightValidAxisTest : public testing::TestWithParam<AxisIndices> {};

TEST_P(BoresightValidAxisTest, ValidAxisIndices) {
    const testing::StrictMock<CMLMessage::Mock> cml_message_mock;
    Boresight article;

    const auto& param = GetParam();

    EXPECT_CALL(cml_message_mock, publish).Times(0);

    // Passes const Boresight::AxisIndex (&)[3] to assign_indices
    article.assign_indices(param.values);
}

INSTANTIATE_TEST_SUITE_P(
    ValidCombinations,
    BoresightValidAxisTest,
    testing::Values(
        // X, Y, Z ordering (even number of negatives -> det = +1)
        AxisIndices{{Boresight::X_AXIS,     Boresight::Y_AXIS,     Boresight::Z_AXIS}},
        AxisIndices{{Boresight::X_AXIS,     Boresight::NEG_Y_AXIS, Boresight::NEG_Z_AXIS}},
        AxisIndices{{Boresight::NEG_X_AXIS, Boresight::Y_AXIS,     Boresight::NEG_Z_AXIS}},
        AxisIndices{{Boresight::NEG_X_AXIS, Boresight::NEG_Y_AXIS, Boresight::Z_AXIS}},

        // X, Z, Y ordering (odd number of negatives -> det = +1)
        AxisIndices{{Boresight::X_AXIS,     Boresight::Z_AXIS,     Boresight::NEG_Y_AXIS}},
        AxisIndices{{Boresight::X_AXIS,     Boresight::NEG_Z_AXIS, Boresight::Y_AXIS}},
        AxisIndices{{Boresight::NEG_X_AXIS, Boresight::Z_AXIS,     Boresight::Y_AXIS}},
        AxisIndices{{Boresight::NEG_X_AXIS, Boresight::NEG_Z_AXIS, Boresight::NEG_Y_AXIS}},

        // Y, X, Z ordering (odd number of negatives -> det = +1)
        AxisIndices{{Boresight::Y_AXIS,     Boresight::X_AXIS,     Boresight::NEG_Z_AXIS}},
        AxisIndices{{Boresight::Y_AXIS,     Boresight::NEG_X_AXIS, Boresight::Z_AXIS}},
        AxisIndices{{Boresight::NEG_Y_AXIS, Boresight::X_AXIS,     Boresight::Z_AXIS}},
        AxisIndices{{Boresight::NEG_Y_AXIS, Boresight::NEG_X_AXIS, Boresight::NEG_Z_AXIS}},

        // Y, Z, X ordering (even number of negatives -> det = +1)
        AxisIndices{{Boresight::Y_AXIS,     Boresight::Z_AXIS,     Boresight::X_AXIS}},
        AxisIndices{{Boresight::Y_AXIS,     Boresight::NEG_Z_AXIS, Boresight::NEG_X_AXIS}},
        AxisIndices{{Boresight::NEG_Y_AXIS, Boresight::Z_AXIS,     Boresight::NEG_X_AXIS}},
        AxisIndices{{Boresight::NEG_Y_AXIS, Boresight::NEG_Z_AXIS, Boresight::X_AXIS}},

        // Z, X, Y ordering (even number of negatives -> det = +1)
        AxisIndices{{Boresight::Z_AXIS,     Boresight::X_AXIS,     Boresight::Y_AXIS}},
        AxisIndices{{Boresight::Z_AXIS,     Boresight::NEG_X_AXIS, Boresight::NEG_Y_AXIS}},
        AxisIndices{{Boresight::NEG_Z_AXIS, Boresight::X_AXIS,     Boresight::NEG_Y_AXIS}},
        AxisIndices{{Boresight::NEG_Z_AXIS, Boresight::NEG_X_AXIS, Boresight::Y_AXIS}},

        // Z, Y, X ordering (odd number of negatives -> det = +1)
        AxisIndices{{Boresight::Z_AXIS,     Boresight::Y_AXIS,     Boresight::NEG_X_AXIS}},
        AxisIndices{{Boresight::Z_AXIS,     Boresight::NEG_Y_AXIS, Boresight::X_AXIS}},
        AxisIndices{{Boresight::NEG_Z_AXIS, Boresight::Y_AXIS,     Boresight::X_AXIS}},
        AxisIndices{{Boresight::NEG_Z_AXIS, Boresight::NEG_Y_AXIS, Boresight::NEG_X_AXIS}}
    ),
    AxisIndicesToString()
);

}
