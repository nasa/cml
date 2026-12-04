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
# don't subscribe test.wake_no_force

test.framework.data_file_name = "Unit_test_data/test1_data.txt"
test.framework.vars_file_name = "Unit_test_data/test1_vars.txt"

# turn off force-generation on the wake model
trick.add_read(1,"""
print('*********************************************************************************')
print('Error message -- trying to start force computation on a WakeFollowingBodyNoForce')
print('*********************************************************************************')

test.wake_no_force.objectB.set_generate_force(True)
test.wake_with_force.objectB.set_generate_force(False)
""")


#drop the mach threshold to a high value to trigger the "not fast enough" shutdown
trick.add_read(2,"""
test.params.mach_off = 1.0
""")

trick.add_read(3,"""
print ( 'total-alpha:', test.objectA.get_total_alpha())
print ( 'drag-area:', test.wake_no_force.objectB.get_drag_area())
test.wake_no_force.objectB.compute_force(1.0)
""")


trick.stop(5)
