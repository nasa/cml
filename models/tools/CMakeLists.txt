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

include(AddCMLLibrary)
add_cml_library(
    NAME
        tools

    HEADERS
        unit_test/models/include/unit_test.hh

    SOURCES
        unit_test/models/src/unit_test.cc
)

include(AddCMLTests)
add_cml_tests(
    NAME
        tools

    SOURCES
        unit_test/models/tests/test_unit_framework.cc
)
