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

# This test is to hit the check at table_manager.cc:380 where the variable_ptr
# going into verify_and_add_dependent_variable() is not a NULL. If it is it 
# fails the sim and prints out the failure message.
print("***TEST: Loads a NULL into the dependent variable table ***\n")
test.create_table_with_NULL()
exec(open("Modified_data/common_input.py").read())
trick.stop(0)
