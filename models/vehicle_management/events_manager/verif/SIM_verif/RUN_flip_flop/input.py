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

drg1 = trick.DRAscii("events_manager_verif_vars")
drg1.set_cycle(1.0)
drg1.freq = trick.DR_Always
trick.add_data_record_group(drg1, trick.DR_Buffer)
events_manager_verif.logging_groups.add_to_list(drg1)
drg1.add_variable("events_manager_verif.base_bool")
drg1.add_variable("events_manager_verif.xx1")

events_manager_verif.framework.data_file_name = "../data/events_manager_ut_data.txt"
events_manager_verif.framework.vars_file_name = "../data/events_manager_ut_variables.txt"

trick.cml.message.set_publish_level( trick.cml.message.Inform)


trick.add_read(1.0,"events_manager_verif.base_bool = True")
trick.add_read(2.0,"events_manager_verif.base_bool = False")
trick.add_read(2.5,"events_manager_verif.base_bool = True")
trick.add_read(3.0,"events_manager_verif.manager.flip_flop.subscribe()")
trick.add_read(4.0,"events_manager_verif.base_bool = False")
trick.add_read(6.0,"events_manager_verif.base_bool = True")
trick.add_read(8.0,"events_manager_verif.base_bool = False")

trick.stop(8)
