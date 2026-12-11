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

"""
This test verifies that the event-action resets the vent schedOnTime parameter and allow
a new "high" mode to start by resetting the vent to low mode:
"""

exec(open("Modified_data/env.py").read())

# The sched_onTime (next high venting) is reset at 8.0 seconds and becomes 13.0 seconds.
# The start_time_high (time when the current high venting started) is reset at 8.0 seconds and becomes 8.0 seconds
trick.add_read(8.0, 
                "two_level_vent_model_obj.vent1.action_reset.specific_execution()")

log_vent_param("vent1", ["sched_onTime", "start_time_high", "high_venting", "force_mag"])

trick.stop(10.0)
