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
This test verifies that the initialization publishes a warning when:
- Randomizing high_duration
- Randomizing high_wait_time
- If:
    - maximum high mode duration is larger than minimum wait time
"""

exec(open("Modified_data/env.py").read())

two_level_vent_model_obj.vent1.high_duration_randFlag = True
two_level_vent_model_obj.vent1.high_duration_min = 1.0
two_level_vent_model_obj.vent1.high_duration_max = 3.0
two_level_vent_model_obj.vent1.dv_max = two_level_vent_model_obj.vent1.accel_mag_high*two_level_vent_model_obj.vent1.high_duration_max;

two_level_vent_model_obj.vent1.wait_time_randFlag = True
two_level_vent_model_obj.vent1.wait_time_min = 2.0
two_level_vent_model_obj.vent1.wait_time_max = 5.0

trick.stop(0.0)
