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
Runs same configuration as RUN_1a, except that disarming and triggering
are now allowed in the same cycle as arming.
At t=1, we now get an immediate disarm
At t=2, we get a re-arm that was not seen in RUN_1a.
At t=5, the event arms AND triggers.
At t=6 and 7, the action-triggers 0 and 1 remain triggered from t=5 even
              though their conditions are not satisfied.
At t=7, when the remaining action-trigger (2) triggers, the event
        modes to HoldAction
At t=9, the time-delay is complete and the event triggers.
'''

exec(open("RUN_1a_basic_config/input.py").read())
verif.manager.event.allow_immediate_actions = True
