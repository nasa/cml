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
This test verifies that a warning message is published a warning when:
    - minimum high mode wait time is larger than the maximum high mode wait time
when randomizing wait time, resetting the flag to False
"""
exec(open("Modified_data/env.py").read())

two_level_vent_model_obj.vent1.wait_time_min = 5.0
two_level_vent_model_obj.vent1.wait_time_max = 3.0
two_level_vent_model_obj.vent1.wait_time_randFlag = True

log_vent_param("vent1", ["wait_time_randFlag", "wait_time_max", "wait_time_min", "high_wait_time"])

trick.stop(0.0)