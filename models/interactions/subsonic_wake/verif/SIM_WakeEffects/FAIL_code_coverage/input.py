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

test.wake_with_force.subscribe();
test.wake_no_force.subscribe()

test.wake_no_force.rev_flow.disable()
test.wake_no_force.prf_model.disable()

test.framework.data_file_name = "Unit_test_data/test1_data.txt"
test.framework.vars_file_name = "Unit_test_data/test1_vars.txt"


trick.add_read(1,"""
print('************************************************')
print('Terminal fault -- set freestream velocity to 0')
print('************************************************')
test.freestream_vel_bodyA = [0,0,0]
test.objectA.compute_freestream_vel_mag()
""")


trick.stop(5)
