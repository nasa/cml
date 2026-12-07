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

# AddCMLLibrary
# --------
#
# This module defines a helper function add_cml_library() which provides a
# common interface to automatically set project-wide options to each CML
# component library.
#
# Arguments:
#
#     NAME: A single value which specifies the name of the library to build.
#           A CMake target called cml_${NAME} will be created, as well as an
#           alias target called cml::${NAME}.
#
#     HEADERS: A list of the header files associated with this library.
#
#     SOURCES: A list of the source files associated with this library.

include_guard()
include(SetCMLCompileWarnings)

function(add_cml_library)
    set(options NO_TEST_VARIANT)
    set(one_value_args NAME)
    set(multi_value_args HEADERS SOURCES)
    cmake_parse_arguments(ARG "${options}" "${one_value_args}" "${multi_value_args}" ${ARGN})

    if(ARG_UNPARSED_ARGUMENTS)
        message(FATAL_ERROR "Unkown arguments passed to add_cml_library: ${ARG_UNPARSED_ARGUMENTS}")
    endif()
    if (NOT DEFINED ARG_NAME)
        message(FATAL_ERROR "Attempted to specify a CML library with no name")
    endif()

    # We always build the main (Trick-flavored) CML library. When unit tests are
    # enabled we ALSO build a parallel "unit test" variant of the library from the
    # same sources, but compiled against JEOD's test-harness memory manager
    # (config_test_harness.hh, selected by omitting TRICK_VER) rather than Trick's.
    # The two variants coexist in a single build: the main library feeds the
    # installed libcml and the Trick sims, while the unit-test variants are
    # aggregated into libcml_unit_test (see the top-level CMakeLists) and linked by
    # the unit tests against the TRICK_BUILD=0 libjeod. Pass NO_TEST_VARIANT to skip
    # the unit-test variant for helper libraries that aren't part of libcml.
    set(_cml_variants main)
    if (CML_BUILD_UNIT_TESTS AND NOT ARG_NO_TEST_VARIANT)
        list(APPEND _cml_variants unit_test)
    endif()

    foreach (_variant IN LISTS _cml_variants)
        if (_variant STREQUAL "unit_test")
            set(LIBRARY_NAME cml_${ARG_NAME}_unit_test)
            set(ALIAS_NAME cml::${ARG_NAME}_unit_test)
        else()
            set(LIBRARY_NAME cml_${ARG_NAME})
            set(ALIAS_NAME cml::${ARG_NAME})
        endif()

        # Define the library and give it an alias in the cml namespace.
        add_library(${LIBRARY_NAME} STATIC)
        add_library(${ALIAS_NAME} ALIAS ${LIBRARY_NAME})

        target_sources(${LIBRARY_NAME}
            PRIVATE
                ${ARG_SOURCES}
            PUBLIC
                FILE_SET HEADERS
                BASE_DIRS ${cml_SOURCE_DIR}/..
                FILES ${ARG_HEADERS}
        )

        # Make the Trick and JEOD include directories dependencies of this target
        # and other downstream targets. Instrument the build for code coverage if
        # CML_CODE_COVERAGE is true.
        target_link_libraries(${LIBRARY_NAME}
            PUBLIC
                m
                Trick::Core
                JEOD::JEOD
                LibXml2::LibXml2
            PRIVATE
                $<$<BOOL:${CML_CODE_COVERAGE}>:--coverage>
                $<$<BOOL:${CML_USE_SANITIZERS}>:-fsanitize=address,undefined>
        )

        target_compile_features(${LIBRARY_NAME}
            PRIVATE
                cxx_std_17
        )

        target_compile_definitions(${LIBRARY_NAME}
            PRIVATE
                _USE_MATH_DEFINES
        )

        # TRICK_VER selects JEOD's Trick memory-manager configuration
        # (config_trick10.hh, via utils/sim_interface/include/config.hh). Only the
        # main library gets it. The unit-test variant omits it so that
        # JEOD_UNIT_TEST selects config_test_harness.hh, matching libjeod built with
        # TRICK_BUILD=0. This definition previously lived on Trick::Core.
        if (NOT _variant STREQUAL "unit_test")
            target_compile_definitions(${LIBRARY_NAME}
                PUBLIC
                    TRICK_VER=${Trick_VERSION_MAJOR}
            )
        endif()

        # Add warning flags. Instrument the build for code coverage if CML_CODE_COVERAGE
        # is true and sanitizing if CML_USE_SANITIZERS is true.
        set_cml_compile_warnings(${LIBRARY_NAME})
        target_compile_options(${LIBRARY_NAME}
            PRIVATE
                $<$<BOOL:${CML_CODE_COVERAGE}>:--coverage>
                $<$<BOOL:${CML_USE_SANITIZERS}>:-fsanitize=address,undefined>
        )

        set_target_properties(
            ${LIBRARY_NAME}
            PROPERTIES POSITION_INDEPENDENT_CODE ON
        )
    endforeach()
endfunction()
