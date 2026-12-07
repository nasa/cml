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

exec(open("RUN_equatorial/input.py").read())
# Re-set the velocity to change the orbit from equatorial to polar
vehicle.state_initialize.velocity = [7692.92895761759, 0, 0]
# Set the direction to be pointing in the same direction the vehicle will be traveling, due north
vehicle.range_from_pfix.reference_data.azimuth = 0.0
