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
This test verifies that the model fails when:
- the user tries to get a two-level vent from a simple vent index.
"""

exec(open("Modified_data/env.py").read())

venting_dir = [1.0, 0.0, 0.0]
two_level_vent_model_obj.vent3.set_direction(venting_dir)
two_level_vent_model_obj.vent3.set_force_magnitude(0.0)
two_level_vent_model_obj.vent3.set_duration(1.0)

two_level_vent_model_obj.vent3.location[0] = 0.0
two_level_vent_model_obj.vent3.location[1] = 1.0
two_level_vent_model_obj.vent3.location[2] = 0.0

two_level_vent_model_obj.two_level_vent_set1.add_vent(two_level_vent_model_obj.vent3)

two_level_vent_model_obj.two_level_vent_set1.get_two_level_vent(2)

trick.stop(0)
