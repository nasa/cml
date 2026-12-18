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

drg = trick.DRAscii("test_data")
drg.set_cycle(1)
drg.freq = trick.DR_Always
trick.add_data_record_group(drg, trick.DR_Buffer)

drg.add_variable("bore.init_option")
drg.add_variable("bore.boresight.rel_state.trans.position[0]")
drg.add_variable("bore.boresight.rel_state.trans.position[1]")
drg.add_variable("bore.boresight.rel_state.trans.position[2]")
drg.add_variable("bore.boresight.rel_state.trans.velocity[0]")
drg.add_variable("bore.boresight.rel_state.trans.velocity[1]")
drg.add_variable("bore.boresight.rel_state.trans.velocity[2]")
drg.add_variable("bore.boresight.sight_angle")
drg.add_variable("bore.boresight.clock_angle")
drg.add_variable("bore.boresight.range")
drg.add_variable("bore.boresight.sight_angle_rate")
drg.add_variable("bore.boresight.clock_angle_rate")
drg.add_variable("bore.boresight.range_rate")
drg.add_variable("bore.boresight.axis_indices[0]")
drg.add_variable("bore.boresight.axis_indices[1]")
drg.add_variable("bore.boresight.axis_indices[2]")
