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
two_trigger_log()
# Don't use these for this scenario but need to be specified anyway.
events_manager_verif.framework.data_file_name = "../data/events_manager_ut_data.txt"
events_manager_verif.framework.vars_file_name = "../data/events_manager_ut_variables.txt"

trick.cml.message.set_publish_level( trick.cml.message.Inform)
events_manager_verif.manager.two_variable_check_or.multi_shot = True


trick.add_read(0.2, "events_manager_verif.base_bool = True")
trick.add_read(0.4, "events_manager_verif.base_bool = False")
trick.add_read(0.7, "events_manager_verif.base_bool = True")
trick.add_read(0.9, "events_manager_verif.base_bool = False")

events_manager_verif.manager.two_variable_check_or.subscribe()
events_manager_verif.manager.two_variable_check_and.subscribe()


trick.stop(1)
