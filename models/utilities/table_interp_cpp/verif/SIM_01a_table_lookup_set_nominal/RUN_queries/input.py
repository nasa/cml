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

# tests the queries available from Generic MultiInputTable and
# TableIndependentVariable

print("*******************************")
print("*** Prior to initialization ***")
print("*******************************")
print("GenericTable -- initialized:"), 
print(testing_model.test_so_defined.single_table.is_initialized())
print("GenericTable -- data_loaded:"),
print(testing_model.test_so_defined.single_table.is_data_loaded())

print("TIV -- is off-table-high:"),
print(testing_model.test_so_defined.indep0.is_off_table_back())
print("TIV -- is off-table-low:"),
print(testing_model.test_so_defined.indep0.is_off_table_front())

print('\n*******************************')
print("*** Post-initialization ***")
print("*******************************")
print('GenericTable -- initialized, loaded'),
trick.add_read(0, """
print(testing_model.test_so_defined.single_table.is_initialized()),
print(testing_model.test_so_defined.single_table.is_data_loaded())
""")
trick.stop(1)
