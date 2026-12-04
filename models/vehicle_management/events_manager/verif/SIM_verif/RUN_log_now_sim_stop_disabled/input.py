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

# Setup to execute the same as RUN_log_now_sim_stop
exec(open("RUN_log_now_sim_stop/input.py").read())

# But disable the sim_stop event
events_manager_verif.manager.base_double_verif.add_to_disable(events_manager_verif.manager.sim_stop_verif)

# Should result in:
# - an error message -- the base_bool_verif event will still try to
#                       subscribe to the now-disabled sim_stop_verif event
# - execution continuing to t=3.0 because sim_stop_verif event will not stop it.

print( '\n'
'*****************************************************************\n'
'ERROR at T=2.0:\n'
'Cannot subscribe to a disabled model\n'
'*****************************************************************\n')

trick.stop(3)
