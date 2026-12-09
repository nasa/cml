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

exec(open("common_input.py").read())
log_control_flags()
log_range_safety()
log_launch_range()

vehicle.planet_rel_state.range_safety.XVRT_Azi = 3.14159265358979
vehicle.planet_rel_state.range_safety.YVRT_Azi = 1.57079632679490
vehicle.planet_rel_state.subscribe_range_safety()
vehicle.planet_rel_state.subscribe_launch_range()
exec(open("Modified_data/set_range_safety_reference.py").read())
