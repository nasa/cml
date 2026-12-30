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
This test verifies that the nominal use case of the two level vents.
Vent 1 has its two time parameters randomized while Vent 2 keeps them fixed.
"""
exec(open("Modified_data/env.py").read())
# Use Default Values in env.py

two_level_vent_model_obj.vent1.wait_time_randFlag     = True
two_level_vent_model_obj.vent1.high_duration_randFlag = True
two_level_vent_model_obj.vent1.wait_time_max          = 5.0
two_level_vent_model_obj.vent1.wait_time_min          = 3.0
two_level_vent_model_obj.vent1.high_duration_min      = 1.0
two_level_vent_model_obj.vent1.high_duration_max      = 2.0

log_all()

trick.stop(10)
