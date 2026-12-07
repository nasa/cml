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

env.de4xx.set_model_number(421)

dynamics.dyn_manager_init.sim_integ_opt = trick.sim_services.Runge_Kutta_4
dynamics.dyn_manager_init.mode = trick.DynManagerInit.EphemerisMode_SinglePlanet
dynamics.dyn_manager_init.central_point_name = "Earth"

exec(open("Modified_data/time_default_config.py").read())
exec(open("Modified_data/set_time.py").read())
set_time_utc(2013,12,1,13,5,1.2)
#*****************************************************************************

exec(open("Modified_data/vehicle_config.py").read())
root_veh_config( veh1, "vehicle1")
sub_veh_config( veh1a, veh1, "vehicle1a")
sub_veh_config( veh1b, veh1, "vehicle1b")

root_veh_config( veh2, "vehicle2")
sub_veh_config( veh2a, veh2, "vehicle2a")
veh2.state_init.position = [0.0, 6500000.0, 500000.0]
veh2.state_init.velocity = [8000.0, 0.0, 0.0]
