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

vehicle.state_initialize.position_input_data_type = trick.cml.StateInitialize.Inertial
vehicle.state_initialize.velocity_input_data_type = trick.cml.StateInitialize.Inertial
vehicle.state_initialize.attitude_input_data_type = trick.cml.StateInitialize.EulerInertial_YPR
vehicle.state_initialize.att_rate_input_data_type = trick.cml.StateInitialize.BodyInertialRate

import math
vehicle.state_initialize.yaw = math.pi/2
vehicle.state_initialize.pitch = 0.0
vehicle.state_initialize.roll = math.pi
vehicle.state_initialize.roll_rate_body = 1.0
vehicle.state_initialize.pitch_rate_body = -1.0
vehicle.state_initialize.yaw_rate_body = 2.0
vehicle.state_initialize.position = [6800000.0, 0.0, 0.0]
vehicle.state_initialize.velocity = [0.0, 8000.0, 0.0]
