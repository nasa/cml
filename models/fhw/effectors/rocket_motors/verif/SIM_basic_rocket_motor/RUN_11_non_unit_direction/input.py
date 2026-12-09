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

# This unit test checks for a legitimate unit-vector specification
exec(open("RUN_02_not_active/input.py").read())
rocket_motor.basic_motor.commanded = True
rocket_motor.basic_motor.thrust_unit_motor = [1.0, 2.0, 3.0]
print("**********************************************")
print("Command motor with a non-unit direction vector")
print("**********************************************")
trick.stop(0.01)
