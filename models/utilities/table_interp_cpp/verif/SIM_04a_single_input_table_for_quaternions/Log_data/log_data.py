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

dr_group = trick.DRAscii("test_data")
dr_group.set_cycle(1.0)
dr_group.freq = trick.DR_Always
dr_group.add_variable("test.independent")
for ii in range(4):
  dr_group.add_variable("test.output_quaternion_simple[%d]" %ii)
for ii in range(4):
  dr_group.add_variable("test.output_quaternion_default[%d]" %ii)
for ii in range(4):
  dr_group.add_variable("test.output_quaternion_array[%d]" %ii)
for ii in range(4):
  dr_group.add_variable("test.output_quaternion_linear[%d]" %ii)

dr_group.add_variable("test.output_quaternion_Quaternion.scalar")
for ii in range(3):
  dr_group.add_variable("test.output_quaternion_Quaternion.vector[%d]" %ii)

trick.add_data_record_group(dr_group, trick.DR_Buffer)
