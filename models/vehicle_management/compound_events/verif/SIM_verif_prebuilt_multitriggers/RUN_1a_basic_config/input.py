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

'''
Run according to the config specified in verif_eevnts_manager.hh
with default options.

Note -- at t=5, the event arms but cannot trigger because default
behavior prevents triggering on the same cycle as arming.
See RUN_1b for change to this behavior.
'''
exec(open("Log_data/log_data.py").read())
verif.framework.vars_file_name = "Unit_test_data/vars.txt"
verif.framework.data_file_name = "Unit_test_data/data.txt"

verif.manager.enabled = True
trick.cml.message.set_publish_level( trick.cml.message.Debug)

verif.manager.event.subscribe();

trick.stop(10)
