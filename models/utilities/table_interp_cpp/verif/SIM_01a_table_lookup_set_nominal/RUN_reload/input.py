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

exec(open("Log_data/log_data.py").read())

print('\n***********************************************')
print("Error message - need to first call clear_data()")
print("***********************************************")
trick.add_read(2,"""
testing_model.reload_data_indep_no_clear()
""")
trick.add_read(5,"""
testing_model.reload_data_indep()
""")
trick.add_read(7,"""
testing_model.test_so_defined.single_table_vals[1][1][1] = 5111
testing_model.reload_data_dep()
""")

trick.stop(9)
