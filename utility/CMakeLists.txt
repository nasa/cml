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

# This target exists for CML's static analysis tools. Headers which aren't included
# by any source file aren't analyzed by clang-tidy. Therefore, we use this empty
# source file to include the Trickification S_source.hh file, which by necessity
# includes all CML headers.
include(AddCMLLibrary)
add_cml_library(
    # This static-analysis helper is not part of libcml and includes the Trick-
    # flavored trickification source, so it has no test-harness variant.
    NO_TEST_VARIANT

    NAME
        all_headers

    SOURCES
        all_headers.cc
)

target_link_libraries(cml_all_headers
    PUBLIC
        LibXml2::LibXml2
)

# This function copies a prebuilt Trick library, such as libtrick.a, to the build
# directory and converts all of the library's internal symbols from strong symbols
# to weak symbols.
#
# This allows us to link against these unit testing versions of Trick libraries to
# get the native Trick functionality that they provide, while also allowing us to
# override (i.e., mock) some of the functions for testing. Mocked functions are
# built into the cml_mocks target below as strong symbols, which will take
# precedence at link-time.
function(create_trick_unit_test_library LIB_PATH)
    # Rename the library from {original}.a to {original}_unit_test.a and place it
    # in the build directory. For example: libtric.a -> libtrick_unit_test.a.
    get_filename_component(LIBNAME ${LIB_PATH} NAME_WE)
    set(LIB_OUTPUT_DIR ${cml_BINARY_DIR}/trick_unit_test_libs)
    set(LIB_OUTPUT_NAME ${LIB_OUTPUT_DIR}/${LIBNAME}_unit_test.a)
    add_custom_command(
        OUTPUT ${LIB_OUTPUT_NAME}
        COMMAND ${CMAKE_COMMAND} -E make_directory "${LIB_OUTPUT_DIR}"
        COMMAND ${CMAKE_OBJCOPY} --weaken ${LIB_PATH} ${LIB_OUTPUT_NAME}
        DEPENDS ${LIB_PATH}
        COMMENT "Generating unit test version of ${LIBNAME}"
        VERBATIM
    )

    # Create a target that creates the unit test version of this Trick library.
    # It will be named the same as the unit test library's name and will depend
    # on the "weakening" process specified above. Ex. libtrick.a's unit test
    # target will be called "libtrick_unit_test".
    set(TARGET_NAME ${LIBNAME}_unit_test)
    set(GENERATE_TARGET ${TARGET_NAME}_generate)
    add_custom_target(${GENERATE_TARGET} DEPENDS ${LIB_OUTPUT_NAME})
    add_library(${TARGET_NAME} STATIC IMPORTED GLOBAL)
    set_target_properties(${TARGET_NAME} PROPERTIES IMPORTED_LOCATION ${LIB_OUTPUT_NAME})
    add_dependencies(${TARGET_NAME} ${GENERATE_TARGET})
endfunction()

# Create two libraries: one containing mocked CML functionality and one containing
# mocked Trick functionality. CML internal tests will generally always require both,
# but users may pick and choose depending on their project's needs.
if (CML_BUILD_MOCKS)
    if (NOT TARGET GTest::gmock_main)
        # CML's internal build will never hit this case, but users might.
        message(FATAL_ERROR "You're trying to build CML mocks but GMock wasn't found.")
    endif()

    add_library(cml_mocks STATIC)
    add_library(cml::cml_mocks ALIAS cml_mocks)
    target_link_libraries(cml_mocks
        PRIVATE
            GTest::gmock_main
            Trick::Core
            JEOD::JEOD
    )
    target_include_directories(cml_mocks
        PRIVATE
            ${cml_SOURCE_DIR}/..
    )
    target_sources(cml_mocks
        PRIVATE
            mocks/cml/cml_message_mock.cc
        PUBLIC
            FILE_SET HEADERS
            BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}
            FILES
                mocks/cml/cml_message_mock.hh
    )

    add_library(cml_trick_mocks STATIC)
    add_library(cml::trick_mocks ALIAS cml_trick_mocks)
    target_link_libraries(cml_trick_mocks
        PRIVATE
            Trick::Core
            GTest::gmock_main
    )
    target_sources(cml_trick_mocks
        PRIVATE
            mocks/trick/exec_proto_mock.cc
        PUBLIC
            FILE_SET HEADERS
            BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}
            FILES
                mocks/trick/exec_proto_mock.hh
    )
endif()

# See the documentation for the create_trick_unit_test_library above. Here, we
# copy Trick's prebuilt libraries into our local build directory, but with all
# the symbols converted to weak symbols. That way, our mocked Trick functionality
# from the cml_trick_mocks target takes precedence at link time.
if (CML_BUILD_UNIT_TESTS)
    # Unlike the other Trick libraries, we don't use Trick's prebuilt liber7_utils.a.
    # It's compiled with TRICK_VER, so its ER7_UTILS_ALLOC_* macros allocate through
    # Trick's memory manager (TMM_declare_var_1d), which doesn't exist in a unit test.
    # For example, jeod::DynBody's constructor creates an
    # IntegratorResultMergerContainer, whose BogusIntegratorResultMerger::create_copy
    # is compiled into liber7_utils.a. Against the prebuilt library, that fails with
    # "TMM_declare_var_1d() called before MemoryManager instantiation" and
    # std::bad_alloc. Weakening doesn't help: the linker takes the first archive
    # member that defines a symbol, so a strong copy elsewhere doesn't override it.
    #
    # So we build er7_utils from Trick's sources without TRICK_VER (the same way the
    # TRICK_BUILD=0 unit-test libjeod sees the er7_utils headers). Its alloc macros
    # then fall back to plain new/delete. We define ER7_UTILS_UNIT_TEST, which makes
    # er7_utils' config.hh include "config_test_harness.hh". Trick doesn't ship that
    # file, so we put JEOD's sim_interface include directory on the path to supply
    # JEOD's config_test_harness.hh. That's the same configuration the TRICK_BUILD=0
    # libjeod uses. (er7_utils' own `#include "config.hh"` lines resolve next to the
    # including file first, so JEOD's config.hh in that directory doesn't shadow
    # them.) We include trick_integrator.cc because libtrick uses
    # er7_utils::TrickIntegrator.
    set(_ER7_UTILS_DIR ${Trick_SOURCE_INCLUDE_DIRECTORY}/er7_utils)
    file(GLOB _ER7_UTILS_UT_SOURCES CONFIGURE_DEPENDS
        ${_ER7_UTILS_DIR}/integration/*/src/*.cc
        ${_ER7_UTILS_DIR}/interface/src/*.cc
        ${_ER7_UTILS_DIR}/math/src/*.cc
        ${_ER7_UTILS_DIR}/trick/integration/src/*.cc
    )
    add_library(liber7_utils_unit_test STATIC ${_ER7_UTILS_UT_SOURCES})
    set_target_properties(liber7_utils_unit_test PROPERTIES
        OUTPUT_NAME cml_er7_utils_unit_test
        POSITION_INDEPENDENT_CODE ON
    )
    target_include_directories(liber7_utils_unit_test SYSTEM
        PRIVATE
            ${Trick_INCLUDE_DIRECTORY}
            ${Trick_INCLUDE_DIRECTORY}/trick/compat
            ${Trick_SOURCE_INCLUDE_DIRECTORY}
            ${JEOD_HOME}/models/utils/sim_interface/include
    )
    target_compile_definitions(liber7_utils_unit_test
        PRIVATE
            ER7_UTILS_UNIT_TEST
    )
    target_compile_features(liber7_utils_unit_test PRIVATE cxx_std_17)
    # trick_integrator.cc derives from Trick::Integrator, which lives in libtrick.
    target_link_libraries(liber7_utils_unit_test INTERFACE libtrick_unit_test)

    create_trick_unit_test_library(${Trick_LIBRARY})
    create_trick_unit_test_library(${Trick_libtrick_comm})
    create_trick_unit_test_library(${Trick_libtrick_math})
    create_trick_unit_test_library(${Trick_libtrick_pyip})
    create_trick_unit_test_library(${Trick_libtrick_var_binary_parser})
    create_trick_unit_test_library(${Trick_libtrick_connection_handlers})
    create_trick_unit_test_library(${Trick_libtrick_mm})
    create_trick_unit_test_library(${Trick_libtrick_units})

    # We need to specify all the dependencies for Trick just like we do when
    # finding the real versions of each Trick library.
    add_library(cml::trick_unit_testing_libs ALIAS libtrick_unit_test)
    target_link_libraries(libtrick_unit_test
        INTERFACE
            dl
            pthread
            udunits2
            liber7_utils_unit_test
            libtrick_comm_unit_test
            libtrick_math_unit_test
            libtrick_pyip_unit_test
            libtrick_var_binary_parser_unit_test
            libtrick_connection_handlers_unit_test
            libtrick_mm_unit_test
            libtrick_units_unit_test
    )
    target_link_libraries(libtrick_mm_unit_test INTERFACE libtrick_unit_test)
    target_link_libraries(libtrick_pyip_unit_test INTERFACE libtrick_unit_test)
endif()
