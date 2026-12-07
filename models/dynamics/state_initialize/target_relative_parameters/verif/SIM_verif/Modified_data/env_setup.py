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

test.planet.pfix.state.rot.ang_vel_this = [0,0,1]
test.planet.r_eq = 10E3
test.planet.r_pol = 9.9995E3
test.planet.e_ellipsoid = 0.01

test.tr_params_to_R3.set_planet( test.planet)
test.tr_R3_to_params.set_planet( test.planet)

test.tgt_alt = 0
test.tgt_lat = 0
test.tgt_lon = math.radians(90)
test.K_theta = 0.9

test.ref_alt = 10000
test.ref_lat = math.radians(30)
test.ref_lon = math.radians(-100)

test.ref_position = [0, 0, 10000]

if (test.framework_provides_R3):
  test.framework.data_file_name = "Unit_test_data/data_R3.txt"
  test.framework.vars_file_name = "Unit_test_data/variables_R3.txt"
else:
  test.framework.data_file_name = "Unit_test_data/data_params.txt"
  test.framework.vars_file_name = "Unit_test_data/variables_params.txt"
