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
log_test_data( 1.0 )

mass_test.mass_init.mass = 1000.0
mass_test.mass_init.inertia = [[1.0,0.0,0.0],[0.0,1.0,0.0],[0.0,0.0,1.0]]
mass_test.mass_init.position = [0.0,0.0,0.0]
mass_test.mass_init.pt_orientation.data_source = trick.Orientation.InputMatrix
mass_test.mass_init.pt_orientation.trans = [[1,0,0],[0,0,1],[0,-1,0]]

mass_test.tank.residual_mass = 50.0

# Unit_test files:
mass_test.framework.data_file_name = "Unit_test_data/data.txt" 
mass_test.framework.vars_file_name = "Unit_test_data/variables.txt" 

trick.stop(6)
