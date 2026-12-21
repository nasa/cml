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

# AddJEODUnitTestLibrary
# ----------------------
#
# When linking against a libjeod for unit tests, we need to make sure that we're
# linking against a version that was built specifically for unit testing (i.e.,
# with TRICK_BUILD=0). This removes references to Trick's memory manager and
# allows us to use a decent chunk of JEOD functionality without having to stand
# up an entire Trick environment.
#
# We could rely on users providing their own unit testing version of JEOD, but
# it's much easier to just built it ourselves by declaring it as an external
# CMake project and having CMake handle it for us.

# This module creates the following target:
#
#     cml::jeod_unit_test : an imported static libjeod.a compiled with
#                           TRICK_BUILD=0, suitable for linking into unit tests.

include_guard()

set(JEOD_UT_BINARY_DIR ${cml_BINARY_DIR}/jeod_unit_test)
set(JEOD_UT_LIBRARY ${JEOD_UT_BINARY_DIR}/libjeod.a)

# Configure and build the unit test libjeod from the JEOD sources.
include(ExternalProject)
ExternalProject_Add(lib_jeod_unit_test
    SOURCE_DIR ${JEOD_HOME}
    BINARY_DIR ${JEOD_UT_BINARY_DIR}
    DOWNLOAD_COMMAND ""
    UPDATE_COMMAND ""
    CMAKE_ARGS
        -DTRICK_BUILD=0
        -DENABLE_UNIT_TESTS=0
        -DCMAKE_CXX_FLAGS="-DJEOD_UNIT_TEST=1 -DUSE_ER7_UTILS_INTEGRATORS=1"
        -DCMAKE_POSITION_INDEPENDENT_CODE=ON
    BUILD_COMMAND ${CMAKE_COMMAND} --build ${JEOD_UT_BINARY_DIR} --target jeod --parallel
    INSTALL_COMMAND ""
    BUILD_BYPRODUCTS ${JEOD_UT_LIBRARY}
)

# Expose the built archive as an imported target. The build step above is wired
# in as a dependency so the archive is produced before any consumer links it.
add_library(jeod_unit_test STATIC IMPORTED GLOBAL)
set_target_properties(jeod_unit_test PROPERTIES
    IMPORTED_LOCATION ${JEOD_UT_LIBRARY}
)
add_dependencies(jeod_unit_test lib_jeod_unit_test)

# JEOD (TRICK_BUILD=0) still needs er7_utils and the rest of the Trick symbols it
# references. Link against CML's Trick unit-test libraries, which also keeps the
# static-library link order correct (jeod before er7_utils). Those libraries use a
# non-Trick er7_utils built from source (see utility/CMakeLists.txt), so er7_utils
# allocations don't go through Trick's memory manager either.
target_link_libraries(jeod_unit_test INTERFACE cml::trick_unit_testing_libs)

add_library(cml::jeod_unit_test ALIAS jeod_unit_test)
