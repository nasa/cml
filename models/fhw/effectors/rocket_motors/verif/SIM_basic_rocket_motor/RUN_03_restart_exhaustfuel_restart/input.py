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

# This unit test is used as a baseline to make sure the model works as intended
exec(open("Log_data/log_rocket_motor.py").read())

rocket_motor.mass_init.pt_orientation.data_source = trick.Orientation.InputQuaternion
rocket_motor.mass_init.mass = 30.0 # kg

rocket_motor.vehicle_com = [5.0, 0.0, 0.0] # m

rocket_motor.basic_motor.commanded = True
rocket_motor.basic_motor.motor_can_be_shutdown = True
trick.add_read(4.0, """rocket_motor.basic_motor.commanded = False""")
trick.add_read(6.0, """rocket_motor.basic_motor.commanded = True""")
trick.add_read(12.0, """rocket_motor.basic_motor.commanded = True""")

rocket_motor.basic_motor.position = [0.0, 0.0, 0.0]
rocket_motor.basic_motor.thrust_unit_motor = [1.0, 0.0, 0.0]
rocket_motor.basic_motor.thrust_magnitude = 1000.0
rocket_motor.basic_motor.mass_flow_rate = 5.0

rocket_motor.basic_motor.subscribe()

trick.stop(14.0)
