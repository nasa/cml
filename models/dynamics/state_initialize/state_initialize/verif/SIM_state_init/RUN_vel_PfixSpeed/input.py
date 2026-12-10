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

exec(open("Modified_data/common_input.py").read())

vehicle.state_initialize.velocity_input_data_type = trick.cml.StateInitialize.PfixSpeedGammaAzimuth

vehicle.state_initialize.speed = 1
vehicle.state_initialize.azimuth = 0.523598775598
vehicle.state_initialize.flight_path_angle = 0.523598775598

# Set the earth rotating, otherwise this is identical to inertial case
earth.planet.pfix.state.rot.ang_vel_this = [0.0, 0.0, 7.2921151467063882e-05]
