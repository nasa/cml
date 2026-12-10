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

#include <gtest/gtest.h>
#include "../include/unit_test.hh"

TEST(UnitTestFramework, DefaultConstructorInitializesState) {
    cml::UnitTestFramework utf;

    EXPECT_TRUE(utf.enabled);
    EXPECT_FALSE(utf.cycle_data);
    EXPECT_EQ(utf.vars_file_name, "");
    EXPECT_EQ(utf.data_file_name, "");
    EXPECT_EQ(utf.linked_vars_file_name, "");
    EXPECT_EQ(utf.cycle_overruns_limit, 2u);
}
