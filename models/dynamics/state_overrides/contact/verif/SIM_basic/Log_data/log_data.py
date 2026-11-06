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
dr_group.set_cycle(0.5) # log unit-test value on integer, then override-value on half-integer times
dr_group.freq = trick.DR_Always
trick.add_data_record_group(dr_group, trick.DR_Buffer)

dr_group.add_variable("contact_obj.contact.active")
dr_group.add_variable("contact_obj.contact.contact_detected")

for ii in range(3) :
  dr_group.add_variable("contact_obj.override.composite_body.state.trans.position[" + str(ii) + "]")

for ii in range(3) :
  dr_group.add_variable("contact_obj.override.composite_body.state.trans.velocity[" + str(ii) + "]")

dr_group.add_variable("contact_obj.override.composite_body.state.rot.Q_parent_this.scalar")
for ii in range(3) :
  dr_group.add_variable("contact_obj.override.composite_body.state.rot.Q_parent_this.vector[" + str(ii) + "]")

for ii in range(3) :
  dr_group.add_variable("contact_obj.override.composite_body.state.rot.ang_vel_this[" + str(ii) + "]")

