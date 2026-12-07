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
# CMake build file for external dependencies in CML                            #
#                                                                              #
# Right now the only dependency we need to worry about here is googletest. We  #
# split this into its own module so we can use the EXCLUDE_FROM_ALL argument   #
# with add_subdirectory. That prevents CMake from trying to install googletest #
# in /usr/include when running the `install` target.                           #
#                                                                              #
# There's a more elegant way to do this with the EXCLUDE_FROM_ALL argument for #
# FetchContent_Declare, but that's not available until cmake 3.28.             #
# ---------------------------------------------------------------------------- #

include(FetchContent)

if (CML_BUILD_UNIT_TESTS)
    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.17.0
    )
    FetchContent_MakeAvailable(googletest)
endif()
