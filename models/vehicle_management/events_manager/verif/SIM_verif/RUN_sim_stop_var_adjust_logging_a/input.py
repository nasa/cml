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

exec(open("RUN_sim_stop_var_adjust_logging/input.py").read())
# Repeat the RUN_sim_stop_var_adjust_logging case, but set the adjust_log_verif
# to log-now, which also results in an immediate application of the change
# to the calling frequency.
events_manager_verif.manager.adjust_log_verif.event_action.log_now = True
