# Copyright 2026 National Aeronautics and Space Administration
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

# AddCMLTests
# --------
#
# This module defines a helper function add_cml_tests() which provides a
# common interface to automatically discover unit tests and set common options.
#
# Arguments:
#
#     NAME: A single value which specifies the name of the test to build. A
#           CMake target called cml_${NAME}_test will be created.
#
#     SOURCES: A list of the test source files.

include_guard()
include(SetCMLCompileWarnings)

function(add_cml_tests)
    set(options)
    set(one_value_args NAME)
    set(multi_value_args SOURCES)
    cmake_parse_arguments(ARG "${options}" "${one_value_args}" "${multi_value_args}" ${ARGN})

    if(ARG_UNPARSED_ARGUMENTS)
        message(FATAL_ERROR "Unkown arguments passed to add_cml_tests: ${ARG_UNPARSED_ARGUMENTS}")
    endif()
    if (NOT DEFINED ARG_NAME)
        message(FATAL_ERROR "Attempted to specify a CML test with no name")
    endif()

    if (NOT CML_BUILD_UNIT_TESTS)
        return()
    endif()

    set(TEST_NAME cml_${ARG_NAME}_test)
    add_executable(${TEST_NAME} ${ARG_SOURCES})

    target_link_libraries(${TEST_NAME}
        PRIVATE
            cml::cml_mocks
            cml::trick_mocks
            cml::trick_unit_testing_libs
            cml::cml_unit_test
            Trick::Core
            JEOD::Core
            GTest::gtest_main
            GTest::gmock_main
            $<$<BOOL:${CML_CODE_COVERAGE}>:--coverage>
            $<$<BOOL:${CML_USE_SANITIZERS}>:-fsanitize=address,undefined>
    )

    target_compile_features(${TEST_NAME}
        PRIVATE
            cxx_std_17
    )

    # Add warnings and instrument the build for code coverage if
    # CML_CODE_COVERAGE is true.
    set_cml_compile_warnings(${TEST_NAME})
    target_compile_options(${TEST_NAME}
        PRIVATE
            $<$<BOOL:${CML_CODE_COVERAGE}>:--coverage>
            $<$<BOOL:${CML_USE_SANITIZERS}>:-fsanitize=address,undefined>
    )

    include(GoogleTest)
    gtest_discover_tests(${TEST_NAME} DISCOVERY_TIMEOUT 300)
endfunction()
