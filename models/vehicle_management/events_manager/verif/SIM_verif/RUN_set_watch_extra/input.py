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

exec(open("Log_data/log_events_manager_verif.py").read())
events_manager_verif.framework.data_file_name = "../data/events_manager_ut_data.txt"
events_manager_verif.framework.vars_file_name = "../data/events_manager_ut_variables.txt"

trick.cml.message.set_publish_level( trick.cml.message.Inform)
# Trigger basic event when sim_time is larger than position
events_manager_verif.manager.reference_var_verif.subscribe()

# Change adjust_log_verif event to be based off xx1
events_manager_verif.manager.adjust_log_verif.subscribe()
events_manager_verif.manager.adjust_log_verif.set_watch_primitives(trick.get_address("events_manager_verif.xx1"), 1.0)
trick.add_read(3.0,"events_manager_verif.xx1 = 2.0")

# Change sim_stop_verif event to be based off when xx2 < xx_in
events_manager_verif.manager.sim_stop_var_verif.subscribe()
events_manager_verif.manager.sim_stop_var_verif.set_watch_primitives(trick.get_address("events_manager_verif.xx2"),trick.get_address("events_manager_verif.xx_in"))

trick.add_read(5.0,"events_manager_verif.xx2 = -1.0")

# event shuts the sim off prior to the set time
trick.sim_services.exec_set_terminate_time(9.0)
