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

# ---------------------------------------------------------------------------- #
# CMake build file for the JSC Engineering EG Division Common Model Library    #
#                                                                              #
# This build file requires at minimum CMake 3.24 because of the following      #
# feature(s):                                                                  #
#     The COMPILE_WARNING_AS_ERROR target property.                            #
# ---------------------------------------------------------------------------- #
cmake_minimum_required(VERSION 3.24..3.26)

project(cml
    VERSION 0.3.0
    DESCRIPTION "The JSC Engineering EG Division Common Model Library"
    HOMEPAGE_URL "https://github.com/nasa/cml"
    LANGUAGES C CXX
)
message(STATUS "Configuring Common Model Library (CML) CMake build")

list(APPEND CMAKE_MODULE_PATH "${cml_SOURCE_DIR}/cmake")

# ---------------------------------------------------------------------------- #
# Specify CML build options                                                    #
# ---------------------------------------------------------------------------- #
option(CML_BUILD_UNIT_TESTS
"Build unit tests. Note that this requires Trick libraries to be built \
beforehand, and the CMake configuration step will fail if libtrick cannot be \
found." OFF)

option(CML_BUILD_MOCKS
"Build a library of mocked CML and Trick functionality. Users can set this \
option to ON while keeping CML_BUILD_UNIT_TESTS OFF to build the CML mocks for \
their tests but to not build the CML unit tests." OFF)

option(CML_CODE_COVERAGE "Instrument the build to enable coverage profiling." OFF)

option(CML_WARNINGS_AS_ERRORS "Treat all compiler warnings as errors." OFF)

option(CML_USE_SANITIZERS
"Build with address sanitizer and undefined behavior sanitizer." OFF)

# ---------------------------------------------------------------------------- #
# Locate common CML dependencies:                                              #
#                                                                              #
#     Trick: NASA's simulation framework, which many CML models depend on      #
#     JEOD: JSC Engineering Orbital Dynamics, which many CML models either     #
#           depend on or extend                                                #
#                                                                              #
# Also locate dependencies for CML sub-libraries:                              #
#                                                                              #
#     LibXml2: Required by the XML Helper model                                #
#                                                                              #
# The final dependency is googletest for our unit tests, which we declare in   #
# the externals directory. See below for an explanation.                       #
# ---------------------------------------------------------------------------- #
find_package(Trick 25.1.0 REQUIRED COMPONENTS Core OPTIONAL_COMPONENTS Library)
find_package(JEOD 5.4 REQUIRED COMPONENTS Core)
find_package(LibXml2 REQUIRED)

if (NOT Trick_Library_FOUND AND CML_BUILD_UNIT_TESTS)
    message(FATAL_ERROR "Could not find one or more of the prebuilt Trick libraries, which are mandatory for unit tests")
endif()

# Specify the installation directory, which depends on the TRICK_HOST_CPU.
set(CML_INSTALL_DIR ${cml_SOURCE_DIR}/lib/${Trick_HOST_CPU})

# Below we include the externals directory, which has instructions for grabbing
# googletest if testing is enabled. We have to split this into its own sub-
# directory to provide the EXCLUDE_FROM_ALL flag, which prevents CMake from
# trying to install googletest at the system level when we run the `install`
# target.
add_subdirectory(externals EXCLUDE_FROM_ALL)

# ---------------------------------------------------------------------------- #
# Include project-wide utilities.                                              #
# ---------------------------------------------------------------------------- #
add_subdirectory(utility)

if (CML_BUILD_UNIT_TESTS)
    enable_testing()

    # Build the unit testing version of libjeod.a. Specify it as a dependency of
    # JEOD Core so any unit test executable which depends on JEOD also links against
    # the unit test libjeod.a.
    include(AddJEODUnitTestLibrary)
    set_property(TARGET jeod_core PROPERTY INTERFACE_LINK_LIBRARIES cml::jeod_unit_test)
endif()

# ---------------------------------------------------------------------------- #
# Build libcml as both a static and shared library.                            #
#                                                                              #
# The libraries are built by combining the various sub-libraries of CML. Each  #
# model directory has an associated sub-library.                               #
#                                                                              #
# Note: we declare the targets for the main CML library first, without any     #
# sources. CML is fairly inter-dependent, so our unit tests link to the main   #
# libcml, rather than the corresponding sub-library. So these targets must     #
# exist ahead of time. We add the sources to the libcml targets further down.  #
# ---------------------------------------------------------------------------- #
add_library(cml_static STATIC)
add_library(cml::cml_static ALIAS cml_static)
set_target_properties(cml_static PROPERTIES OUTPUT_NAME cml)

add_library(cml_shared SHARED)
add_library(cml::cml_shared ALIAS cml_shared)
set_target_properties(cml_shared PROPERTIES OUTPUT_NAME cml)

# When building unit tests we additionally assemble libcml_unit_test: the same CML
# sources, but compiled without TRICK_VER defined and linked against the unit test
# version of libjeod.a.
if (CML_BUILD_UNIT_TESTS)
    add_library(cml_unit_test SHARED)
    add_library(cml::cml_unit_test ALIAS cml_unit_test)
    set_target_properties(cml_unit_test PROPERTIES OUTPUT_NAME cml_unit_test)
endif()

# Iterate over each CML component (i.e., model directory). Include the associated
# CMake file and add the sub-library as a target object for the main libcml.
set(CML_HEADER_FILES)
set(CML_SOURCE_FILES)
set(CML_COMPONENTS
    dynamics
    environment
    fhw
    interactions
    tools
    utilities
    vehicle_management
)
foreach (component ${CML_COMPONENTS})
    add_subdirectory(models/${component})
    target_sources(cml_static PRIVATE $<TARGET_OBJECTS:cml::${component}>)
    target_sources(cml_shared PRIVATE $<TARGET_OBJECTS:cml::${component}>)
    if (CML_BUILD_UNIT_TESTS)
        target_sources(cml_unit_test PRIVATE $<TARGET_OBJECTS:cml::${component}_unit_test>)
    endif()

    # Save a list of all CML header files for use in other places. Headers are
    # already stored as absolute paths.
    get_target_property(_COMPONENT_HEADERS cml::${component} HEADER_SET)
    list(APPEND CML_HEADER_FILES ${_COMPONENT_HEADERS})

    # Save a list of all CML source files for use in other places. Note that source
    # files are stored relative to their subdirectory, so we need to do a bit more
    # work to convert these to absolute paths.
    get_target_property(_COMPONENT_SRCDIR cml::${component} SOURCE_DIR)
    get_target_property(_COMPONENT_SOURCES cml::${component} SOURCES)
    foreach (_src ${_COMPONENT_SOURCES})
        if (NOT IS_ABSOLUTE "${_src}")
            set(_src "${_COMPONENT_SRCDIR}/${_src}")
        endif()
        list(APPEND CML_SOURCE_FILES "${_src}")
    endforeach()
endforeach()

# Set library dependencies for libcml. This is mostly for unit test executables
# that rely on libcml.
set(_cml_libs cml_static cml_shared)
if (CML_BUILD_UNIT_TESTS)
    list(APPEND _cml_libs cml_unit_test)
endif()

foreach(_lib IN LISTS _cml_libs)
    target_link_libraries(${_lib}
        PUBLIC
            LibXml2::LibXml2
            $<$<BOOL:${CML_USE_SANITIZERS}>:-fsanitize=address,undefined>
        PRIVATE
            $<$<BOOL:${CML_CODE_COVERAGE}>:--coverage>
    )
    target_include_directories(${_lib}
        INTERFACE ${cml_SOURCE_DIR}/..
    )
endforeach()

# ---------------------------------------------------------------------------- #
# Create Trickification target                                                 #
# ---------------------------------------------------------------------------- #
add_subdirectory(trickified)

# ---------------------------------------------------------------------------- #
# Build documentation                                                          #
# ---------------------------------------------------------------------------- #
add_subdirectory(docs)

# ---------------------------------------------------------------------------- #
# Set up installation targets                                                  #
# ---------------------------------------------------------------------------- #
install(
    TARGETS
        cml_static
        cml_shared
    DESTINATION
        ${CML_INSTALL_DIR}/${CMAKE_BUILD_TYPE}
)
