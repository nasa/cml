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

exec(open("RUN_conical/input.py").read())

vehicle.body.integ_frame_name = "Moon.inertial"
vehicle.state_initialize.planet_name = "Moon"
vehicle.state_initialize.position = [-20.717E6, 89.749E6, 38.935E6]
trick.sim_services.exec_set_terminate_time(250000)
