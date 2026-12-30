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
This test verifies that an error message is published a warning when:
- the maximum delta-V is reached, resetting the high mode duration to match maximum delta-V
"""
exec(open("Modified_data/env.py").read())

two_level_vent_model_obj.vent2.dv_max  = 3.0

# Calculated delta-V is equal to 6.0 m/s > 3.0 m/s
# Resetting high duration to 1.0s
log_vent_param("vent2", ['high_duration','dv_mag','dv_max','high_venting','force_mag'])

trick.stop(1.0)
