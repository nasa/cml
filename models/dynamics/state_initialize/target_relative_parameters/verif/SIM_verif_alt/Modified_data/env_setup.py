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

import math

test.K_theta = 0.9

test.ref_position = [0, 0, 10]

# Make sure that both sets get the same target position.
test.tr_params_to_R3.target_point = [10.0, 5.0, 1.0]
test.tr_R3_to_params.target_point = [10.0, 5.0, 1.0]

test.tr_params_to_R3.omega_planet[2] = 1.0
test.tr_R3_to_params.omega_planet[2] = 1.0


if (test.framework_provides_R3):
  test.framework.data_file_name = "Unit_test_data/data_R3.txt"
  test.framework.vars_file_name = "Unit_test_data/variables_R3.txt"
else:
  test.framework.data_file_name = "Unit_test_data/data_params.txt"
  test.framework.vars_file_name = "Unit_test_data/variables_params.txt"
