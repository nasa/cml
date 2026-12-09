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

set(CML_DOCS_OUTPUT_DIRECTORY ${cml_SOURCE_DIR}/build/docs)
set(CML_XML_OUTPUT_DIRECTORY ${CML_DOCS_OUTPUT_DIRECTORY}/doxygen/xml)

add_subdirectory(doxygen)
add_subdirectory(sphinx)

if (TARGET Doxygen::doxygen AND TARGET Sphinx::Sphinx)
    add_custom_target(documentation
        DEPENDS
            doxygen
            sphinx
        COMMENT "Building Doxygen and Sphinx documentation"
    )
else()
    if (NOT TARGET Doxygen::doxygen)
        message(WARNING "Doxygen not found. Cannot build documentation.")
    endif()
    if (NOT TARGET Sphinx::Sphinx)
        message(NOTICE "Sphinx not found. Cannot build documentation.")
    endif()
endif()
