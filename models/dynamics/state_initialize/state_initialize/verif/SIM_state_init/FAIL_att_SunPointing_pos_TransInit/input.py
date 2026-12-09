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

exec(open("RUN_att_SunPointing/input.py").read())

# Attitude input of SunPointing does not work with trans_init
# Set position input to TransInit to show incompatibility
vehicle.state_initialize.position_input_data_type = trick.cml.StateInitialize.TransInit

vehicle.state_initialize.trans_init.reference_ref_frame_name = "Earth.inertial"
vehicle.state_initialize.trans_init.body_frame_id = "composite_body"
vehicle.state_initialize.trans_init.position = [6600000.0, 0.0, 0.0]
vehicle.state_initialize.velocity_input_data_type = trick.cml.StateInitialize.Off
