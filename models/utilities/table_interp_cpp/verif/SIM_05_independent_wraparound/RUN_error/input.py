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

print("***** test pre-init execution ******")
test.tiv_error.update()


print("***** test double-loading of independent-data ******")
print("***** TIV:load_data(...) will fail, for       ******")
print("***** tiv_name and tiv_noname.                ******")
test.load_independent_data()

print("******* load tiv_error with a single data point   *******")
print("**** No class-specific output, provides check that   ****")
print("**** independent variable is interpreted as constant ****")
test.load_error_data()


trick.stop(0.1)
