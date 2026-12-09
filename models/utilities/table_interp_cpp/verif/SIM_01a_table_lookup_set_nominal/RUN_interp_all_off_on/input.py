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

# This run tests the ability to turn a table on and off mid-sim.  There are 2
# managers and two tables per manager.  Only the multi-table in the
# test_so_defined manager is affected; this sets the values for
# test_so_defined.dependent_vars[0-1].
# test_on_the_fly.dependent_vars[0-2] and test_so_defined.dependent_vars[2]
# should be unaffected.
exec(open("RUN_interp_all/input.py").read())

trick.add_read(20, """
testing_model.test_so_defined.table_set.enable_table_interp(
                              testing_model.test_so_defined.multi_table, False)
""")
trick.add_read(50, """
testing_model.test_so_defined.table_set.enable_table_interp(
                              testing_model.test_so_defined.multi_table, True)
""")
