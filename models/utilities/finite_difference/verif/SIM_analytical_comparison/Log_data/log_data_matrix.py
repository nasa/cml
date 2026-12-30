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

# Initialize ASCII (.csv) data reocrder
dr_group = trick.DRAscii("matrix_data")
dr_group.set_cycle(0.1)
dr_group.freq = trick.DR_Always

#Variables to track

#First derivative
for ii in range(3):
    for jj in range(3):
        dr_group.add_variable(f"fd_obj.an_deriv_mat[{ii}][{jj}]", f"an_deriv[{ii}][{jj}]")
        dr_group.add_variable(f"fd_obj.num_deriv_mat[{ii}][{jj}]", f"Num_deriv[{ii}][{jj}]")        

#Enable logging in the trick sim
trick.add_data_record_group(dr_group, trick.DR_Buffer)


