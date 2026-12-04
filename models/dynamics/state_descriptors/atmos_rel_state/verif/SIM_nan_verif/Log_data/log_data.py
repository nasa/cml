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

def log_three_vector(dr_group, variable_name) :
   for ii in range(0,3) :
      full_name = variable_name + "[" + str(ii) + "]"
      dr_group.add_variable(full_name)

def log_three_matrix(dr_group, variable_name) :
   for ii in range(0,3) :
      full_name = variable_name + "[" + str(ii) + "]"
      log_three_vector(dr_group, full_name)


dr_group = trick.DRAscii("atmos_test_verif")
dr_group.thisown = 0
dr_group.set_cycle(1.0)
dr_group.enable()

log_three_vector(dr_group, "atmos_test_verif.atmos_test.ryp_vector")
log_three_matrix(dr_group, "atmos_test_verif.atmos_test.T_traj_body")

trick.add_data_record_group(dr_group, trick.DR_Buffer)
