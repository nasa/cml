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

test.earth.name = "Earth"
test.earth.r_eq = 6378137.0
test.earth.e_ellip_sq = 0.006694379990141
test.gravity_source.name = "Earth"

if test.framework.enabled:
  test.framework.data_file_name = "Unit_test_data/data.txt"
  test.framework.vars_file_name = "Unit_test_data/variables.txt"

# Set the termination time.  The termination time should be the number of tests
# that you will perform minus one (because the first test is at t = 0).
# Remember the last line of csv file not properly displayed in Trick DP plotting
# tool (known issue)
  f = open(test.framework.data_file_name, "r")
  num_tests = len(f.readlines())
  print("Number of tests: " + str(num_tests))
  trick.stop(num_tests - 1)

# FOR DEBUGGING ONLY
#trick.real_time_enable()
#trick.sim_control_panel_set_enabled(True)
