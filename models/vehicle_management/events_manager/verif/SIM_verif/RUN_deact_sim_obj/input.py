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
drg2.add_variable("events_manager_verif.manager.deact_sim_obj_verif.active")
trick.cml.message.set_publish_level( trick.cml.message.Inform)

events_manager_verif.framework.data_file_name = "../data/events_manager_ut_data.txt"
events_manager_verif.framework.vars_file_name = "../data/events_manager_ut_variables.txt"

# Deactivate the sim object, should occur at t = 5.0
# This will stop the framework manager and the copy_time method
# Consequently, the position and sim_time variables should freeze at x=2.5m and
# t=5 respectively while the sim continues to t=9
events_manager_verif.manager.deact_sim_obj_verif.subscribe()

# Set the sim to shut sim off after t = 5.0
trick.sim_services.exec_set_terminate_time(9.0)
