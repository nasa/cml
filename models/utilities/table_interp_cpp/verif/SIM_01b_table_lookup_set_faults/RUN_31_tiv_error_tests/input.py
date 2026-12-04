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

print("***TEST: calling TableIndependentVariable.load_data with a NULL array***")
test.test_tiv_null();

print("***TEST: calling TableIndependentVariable.load_data with array size 0***")
test.test_zero_length();

print("***TEST: calling TableIndependentVariable.load_data with non-monotonic data***")
test.test_non_monotonic();

print("***TEST: calling TableIndependentVariable.load_data with duplicate values***")
test.test_duplicate_values();

trick.stop(0)
