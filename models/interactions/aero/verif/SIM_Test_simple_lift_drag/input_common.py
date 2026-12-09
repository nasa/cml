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

aero.interface.subscribe()

# Put some dummy values in for environment factors; the environment is not
# being computed and without these we would get div-0 warnings.
aero.body.composite_body.state.trans.position = [0.0, 0.0, -1.0]
aero.atmos_exec.out.wind_velocity_eci = [-1.0, 0.0, 0.0]
aero.atmos_exec.out.speed_of_sound = 1.0
aero.geodetic_altitude = 100

aero.framework.data_file_name = "Unit_test_data/data.txt"
aero.framework.vars_file_name = "Unit_test_data/variables.txt"

trick.stop(12)
