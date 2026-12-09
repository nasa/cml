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

exec(open("RUN_no_atmos/input.py").read())

veh1.atmos_exec.atmos_model = trick.cml.AtmosphereExec.ATMOS_STD76
veh2.atmos_exec.atmos_model = trick.cml.AtmosphereExec.ATMOS_STD76

veh1.atmos_exec.winds_model = trick.cml.AtmosphereExec.WINDS_SIMPLE
veh2.atmos_exec.winds_model = trick.cml.AtmosphereExec.WINDS_SIMPLE


test_data = [ # altitude:
              300000, 200000, 150000, 100000,
              # wind-blowing-from direction:
                 0.0,    3.0,    6.0,    1.0,
              # wind-magnitude:
                  15,     14,     13,     12]
earth.simple_wind.assign_dir_mag_data( test_data,
                                       4) #4 values per variable
