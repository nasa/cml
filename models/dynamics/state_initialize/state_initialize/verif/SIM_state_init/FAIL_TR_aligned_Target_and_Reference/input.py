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

# Align the Target and Reference position vectors
# This will result in termination of the simulation.
vehicle.state_initialize.position_input_data_type        = trick.cml.StateInitialize.TR_GeodAlt_RngAng_RotAng
vehicle.state_initialize.ref_point_altitude              = 0.0
vehicle.state_initialize.ref_point_latitude              = 0.0
vehicle.state_initialize.ref_point_longitude             = 0.0
vehicle.state_initialize.TR_param.target_point_altitude  = vehicle.state_initialize.ref_point_altitude
vehicle.state_initialize.TR_param.target_point_latitude  = vehicle.state_initialize.ref_point_latitude
vehicle.state_initialize.TR_param.target_point_longitude = vehicle.state_initialize.ref_point_longitude
