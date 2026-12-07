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

exec(open("input_common.py").read())

trick.add_read(
    0.0,
    """
print('******** Testing zero-dsl **************')
aero.interface.output.drag_force = 1.0
aero.interface.output.lift_force = 2.0
aero.interface.output.side_force = 3.0
aero.interface.output.LoD = 4.0
print(aero.interface.output.drag_force, aero.interface.output.lift_force, aero.interface.output.side_force, aero.interface.output.LoD)
aero.interface.output.zero_dsl()
print(aero.interface.output.drag_force, aero.interface.output.lift_force, aero.interface.output.side_force, aero.interface.output.LoD)
print('******** Testing zero-torque **************')
aero.interface.output.torque = [1.0, 2.0, 3.0]
aero.interface.output.moment_mrc = [11.0, 12.0, 13.0]
print(aero.interface.output.torque, aero.interface.output.moment_mrc)
aero.interface.output.zero_torque()
print(aero.interface.output.torque, aero.interface.output.moment_mrc)
""",
)

trick.stop(0)
