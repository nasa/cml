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

exec(open("RUN_interp_all/input.py").read())
trick.add_read(0,"""
print('applying bias of 1000 to index 14 of table data')
print('Manually check testing_model.test_so_defined.single_table.data for confirmation')
testing_model.test_so_defined.single_table.bias_data(1000.0,14)
print('')
print('applying bias of +1.0 to indices 0,1,2:')
testing_model.test_so_defined.print_tiv_indep1()
testing_model.test_so_defined.indep1.bias_data( 1.0,0,2)
testing_model.test_so_defined.print_tiv_indep1()
print('')
print('applying bias of -2.0 to index 0:')
testing_model.test_so_defined.print_tiv_indep1()
testing_model.test_so_defined.indep1.bias_data(-2.0,0)
testing_model.test_so_defined.print_tiv_indep1()
testing_model.test_so_defined.indep1.bias_data(-1.0,1,2)
""")

trick.add_read(3,"""
testing_model.test_so_defined.indep2.reset_index_front()
""")

trick.add_read(5,"""
testing_model.test_so_defined.indep2.reset_index_back()
""")
trick.stop(9)
