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

exec(open("RUN_mode1/input.py").read())

trick.add_read(0.0,"pistons_unit_test.pistons.unsubscribe()")

trick.add_read(1.0,"""
pistons_unit_test.pistons.add_piston_thruster( pistons_unit_test.pistons.thrusterA)
pistons_unit_test.pistons.add_piston_thruster( pistons_unit_test.extra_piston)
""")

trick.add_read(2.0,"""
pistons_unit_test.pistons.subscribe()
pistons_unit_test.pistons.add_piston_thruster( pistons_unit_test.pistons.thrusterA)
""")

trick.add_read(3.0,"pistons_unit_test.pistons.set_mode(trick.cml.PistonThrusterGroupParams.TimeTableLookup)")
