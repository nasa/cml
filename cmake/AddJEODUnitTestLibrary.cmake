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
# The prebuilt libjeod that CML normally links against (JEOD::JEOD) is compiled
# with TRICK_BUILD=1, so it references Trick's memory manager. That memory
# manager is unavailable in a unit-test context, which makes the prebuilt library
# unusable for linking CML's gtest/gmock unit tests (which pull in jeod base-class
# symbols through JEOD's header-only mocks).
#
# To support unit tests, we build a *second* libjeod from the same JEOD sources,
# but with TRICK_BUILD=0. That configuration swaps in JEOD's config_test_harness.hh
# memory manager, which has no Trick dependency. We drive that build directly from
# CML's CMake via ExternalProject so it happens as part of the normal unit-test
# build. CML's CMake no longer references a prebuilt TRICK_BUILD=1 libjeod at all;
# that prebuilt still exists under externals/jeod and is used only by the Trick
# verification sims, which build outside of CMake.
#
# This module creates the following target:
#
#     cml::jeod_unit_test : an imported static libjeod.a compiled with
#                           TRICK_BUILD=0, suitable for linking unit tests.
#
# The caller re-points the JEOD::JEOD interface's link library to this target so
# that every unit-test consumer -- test executables, cml_mocks, the CML libraries
# themselves -- resolves jeod symbols against the TRICK_BUILD=0 library. Combined
# with CML being compiled without TRICK_VER for unit tests (see add_cml_library),
# both the compiled flavor and the linked flavor of JEOD are the test harness.

include_guard()
include(ExternalProject)

# The JEOD unit-test library is built out-of-source under CML's build tree. This
# is deliberately separate from the make-based build directory
# (externals/jeod/build_${cpu}) and its install directory (lib_jeod_${cpu}) that
# produce the prebuilt TRICK_BUILD=1 library, so that both can coexist.
set(JEOD_UT_BINARY_DIR ${cml_BINARY_DIR}/jeod_unit_test)
set(JEOD_UT_LIBRARY ${JEOD_UT_BINARY_DIR}/libjeod.a)

# Configure and build the TRICK_BUILD=0 libjeod from the JEOD sources.
#
# Notes:
#   * ENABLE_UNIT_TESTS must stay 0: ENABLE_UNIT_TESTS=1 would append
#     tools/test_harness/src, which does not exist in this checkout, and would add
#     coverage instrumentation we don't want on JEOD. TRICK_BUILD=0 by itself
#     already selects the non-Trick (test harness) memory manager.
#   * DE4XX_ONLY must stay 0 or the `jeod` library target is not created.
#   * We only build the `jeod` target, which avoids compiling the large de4xx
#     ephemeris shared-object data libraries that we don't need for unit tests.
#   * POSITION_INDEPENDENT_CODE is forced on because unit-test executables are
#     linked as PIE, and the JEOD build does not set -fPIC on its own.
ExternalProject_Add(jeod_unit_test_ep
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
add_library(jeod_library_unit_test STATIC IMPORTED GLOBAL)
set_target_properties(jeod_library_unit_test PROPERTIES
    IMPORTED_LOCATION ${JEOD_UT_LIBRARY}
)
add_dependencies(jeod_library_unit_test jeod_unit_test_ep)

# JEOD (TRICK_BUILD=0) still needs er7_utils and the rest of the Trick symbols it
# references. Link against CML's Trick unit-test libraries, which also keeps the
# static-library link order correct (jeod before er7_utils). Those libraries use a
# non-Trick er7_utils built from source (see utility/CMakeLists.txt), so er7_utils
# allocations don't go through Trick's memory manager either.
target_link_libraries(jeod_library_unit_test INTERFACE cml::trick_unit_testing_libs)

add_library(cml::jeod_unit_test ALIAS jeod_library_unit_test)
