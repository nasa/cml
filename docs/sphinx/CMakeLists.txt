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

find_package(Sphinx)

if (TARGET Doxygen::doxygen AND Sphinx_FOUND)
    set(SPHINX_SOURCE ${CMAKE_CURRENT_SOURCE_DIR})
    set(SPHINX_BUILD ${CML_DOCS_OUTPUT_DIRECTORY}/sphinx)
    set(SPHINX_INDEX_FILE ${SPHINX_BUILD}/index.html)

    add_custom_command(
        OUTPUT ${SPHINX_INDEX_FILE}
        COMMAND Sphinx::Sphinx -b html -Dbreathe_projects.CML=${CML_DOCS_OUTPUT_DIRECTORY}/doxygen/xml ${SPHINX_SOURCE} ${SPHINX_BUILD}
        DEPENDS
            doxygen
            ${DOXYGEN_XML_OUTPUT_INDEX}
            ${CML_DOXYGEN_INPUTS}
            conf.py
            index.rst
            Makefile
            _static/cml_theme.css
            _static/trickunits.css
            _static/trickunits.js
            contributing/building-the-docs.rst
            contributing/coding-standards.rst
            contributing/contributing.rst
            contributing/getting-started.rst
            models/cml-namespace.rst
            models/dynamics/boresight.rst
            models/dynamics/index.rst
            models/dynamics/pointing-ref-frame.rst
            models/environment/index.rst
            models/fhw/index.rst
            models/interactions/index.rst
            models/tools/index.rst
            models/utilities/constraint-check.rst
            models/utilities/convert-double-to-words.rst
            models/utilities/env-utils.rst
            models/utilities/index.rst
            models/utilities/subscriptions.rst
            models/vehicle_management/index.rst
        WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
        COMMENT "Generating documentation with Sphinx"
    )
    add_custom_target(sphinx
        DEPENDS ${SPHINX_INDEX_FILE}
    )
endif()
