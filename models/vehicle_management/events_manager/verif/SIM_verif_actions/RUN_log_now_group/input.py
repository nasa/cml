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

trick.CMLMessage.set_publish_level( trick.CMLMessage.Inform)

events_manager_verif.framework.data_file_name = "../data/events_manager_ut_data.txt"
events_manager_verif.framework.vars_file_name = "../data/events_manager_ut_variables.txt"

drg1 = trick.DRAscii("group_log_now_1")
drg1.set_cycle(1.0)
drg1.freq = trick.DR_Always
trick.add_data_record_group(drg1, trick.DR_Buffer)
events_manager_verif.logging_groups.add_to_list(drg1)
drg1.add_variable("events_manager_verif.sim_time")

drg2 = trick.DRAscii("group_log_now_2")
drg2.set_cycle(1.0)
drg2.freq = trick.DR_Always
trick.add_data_record_group(drg2, trick.DR_Buffer)
events_manager_verif.logging_groups.add_to_list(drg2)
drg2.add_variable("events_manager_verif.sim_time")

# Fire logging only for "group_log_now_1" group at t=1.23s, 
# to be logged at t=1.3s due to jobs running at 10Hz
events_manager_verif.manager.log_now_group_verif.subscribe()

# Fire logging for "group_log_now_1" and "group_log_now_2" at t=3.14,
# to be logged at t=3.2s
events_manager_verif.manager.log_now_group_list_verif.subscribe()

trick.sim_services.exec_set_terminate_time(4.0)
