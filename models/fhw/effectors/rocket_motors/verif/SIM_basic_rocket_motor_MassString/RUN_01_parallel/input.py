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
rocket_motor.basic_motor.commanded = True

rocket_motor.mass_init.pt_orientation.data_source = trick.Orientation.InputQuaternion
rocket_motor.mass_init.mass = 10

rocket_motor.vehicle_com = [3.0, 2.0, 1.0]

rocket_motor.motor_prop_string.add_mass_to_string( rocket_motor.motor_prop_a)
rocket_motor.motor_prop_string.add_mass_to_string( rocket_motor.motor_prop_b)
rocket_motor.motor_prop_string.flow_down = False

# Set motor mass props for single nozzle methodology
rocket_motor.basic_motor.position = [1.0, 2.0, 3.0]

# Set thrusting direction
rocket_motor.basic_motor.thrust_unit_motor = [1.0, 0.0, 0.0]

# Set Thrust Magnitude
rocket_motor.basic_motor.thrust_magnitude = 50.0   # N

# Set Mass flow rate
rocket_motor.basic_motor.mass_flow_rate = 3.0

rocket_motor.basic_motor.subscribe()
trick.stop(8)
