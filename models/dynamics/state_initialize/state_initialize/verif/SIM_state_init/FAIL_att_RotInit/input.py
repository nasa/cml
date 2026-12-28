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

vehicle.state_initialize.attitude_input_data_type = trick.cml.StateInitialize.RotInit

vehicle.state_initialize.rot_init.set_subject_body( vehicle.body )
vehicle.state_initialize.rot_init.reference_ref_frame_name = "Earth.inertial"
vehicle.state_initialize.rot_init.body_frame_id = "composite_body"
vehicle.state_initialize.rot_init.orientation.data_source = trick.Orientation.InputEulerRotation
vehicle.state_initialize.rot_init.orientation.euler_sequence = trick.Orientation.Yaw_Pitch_Roll
vehicle.state_initialize.rot_init.orientation.euler_angles = [0.0, 0.0, 0.0]
