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

drg.add_variable("verif.sim_data.time")
drg.add_variable("verif.sim_data.sim_int")
drg.add_variable("verif.sim_data.sim_bool")
drg.add_variable("verif.sim_data.action_assgt")
drg.add_variable("verif.manager.trigger_i.reference_dbl")
drg.add_variable("verif.manager.event.status")
drg.add_variable("verif.manager.event.event_triggered")
drg.add_variable("verif.manager.event.action_triggers.event_triggered")
drg.add_variable("verif.manager.trigger_i.event_triggered")
drg.add_variable("verif.manager.trigger_b.event_triggered")
