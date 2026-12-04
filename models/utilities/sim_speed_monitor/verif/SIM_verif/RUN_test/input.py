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

dr_group = trick.sim_services.DRAscii("test_data")
dr_group.set_cycle(0.1)
dr_group.freq = trick.sim_services.DR_Always
trick.add_data_record_group(dr_group, trick.DR_Buffer)

dr_group.add_variable( "test.sim_speed[0].sim_speed")
dr_group.add_variable( "test.cycle_time[0]")
dr_group.add_variable( "test.sim_speed[1].sim_speed")
dr_group.add_variable( "test.cycle_time[1]")
dr_group.add_variable( "test.sim_speed[2].sim_speed")
dr_group.add_variable( "test.cycle_time[2]")
dr_group.add_variable( "test.sim_speed[3].sim_speed")
dr_group.add_variable( "test.cycle_time[3]")

test.sim_speed[0].subscribe()
test.sim_speed[1].subscribe()
test.sim_speed[2].subscribe()
test.sim_speed[3].subscribe()

trick.stop(3)
