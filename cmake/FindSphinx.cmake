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

find_program(Sphinx_EXECUTABLE NAMES sphinx-build)

if (Sphinx_EXECUTABLE)
    execute_process(
        COMMAND ${Sphinx_EXECUTABLE} --version
        OUTPUT_VARIABLE Sphinx_VERSION
        ERROR_VARIABLE Sphinx_VERSION
    )
    if (Sphinx_VERSION MATCHES "sphinx-build ([0-9]+\\.[0-9]+\\.[0-9]+)")
        set(Sphinx_VERSION_STRING "${CMAKE_MATCH_1}")
    endif()
endif()

include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(Sphinx
    REQUIRED_VARS Sphinx_EXECUTABLE
    VERSION_VAR Sphinx_VERSION_STRING
)

if (Sphinx_FOUND AND NOT TARGET Sphinx::Sphinx)
    mark_as_advanced(Sphinx_EXECUTABLE)
    add_executable(Sphinx::Sphinx IMPORTED GLOBAL)
    set_property(TARGET Sphinx::Sphinx PROPERTY IMPORTED_LOCATION ${Sphinx_EXECUTABLE})
endif()
