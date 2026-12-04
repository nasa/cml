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

"""
Logging data for Target Counter type
"""

drg = trick.sim_services.DRAscii("test_data")
drg.set_cycle(1.0)
drg.freq = trick.sim_services.DR_Always
trick.add_data_record_group(drg, trick.DR_Buffer)

for ii in range(4):
    drg.add_variable(f"test.tgt_counter_vec.target_data[{ii}].value")
    drg.add_variable(f"test.tgt_counter_vec.target_data[{ii}].count")
for ii in range(4):
    drg.add_variable(f"test.tgt_counter_arr.target_data[{ii}].value")
    drg.add_variable(f"test.tgt_counter_arr.target_data[{ii}].count")
for ii in range(4):
    drg.add_variable(f"test.tgt_counter_interval.target_data[{ii}].value")
    drg.add_variable(f"test.tgt_counter_interval.target_data[{ii}].count")
