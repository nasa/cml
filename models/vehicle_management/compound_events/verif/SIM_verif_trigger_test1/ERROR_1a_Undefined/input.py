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

exec(open("Log_data/log_data.py").read())
verif.framework.vars_file_name = "Unit_test_data/vars.txt"
verif.framework.data_file_name = "Unit_test_data/data_1.txt"
trick.cml.message.set_publish_level( trick.cml.message.Debug)
verif.manager.enabled = True
verif.manager.event.subscribe()

'''
set initial value for sim_int; this is important for the MAX and MIN
comparison-logic because the initial MAX/MIN are taken from the initial values
of the monitored variable.
'''
verif.sim_data.sim_int = 1
trick.stop(16)
