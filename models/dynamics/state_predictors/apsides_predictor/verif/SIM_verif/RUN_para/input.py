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

exec(open("RUN_high_ecc/input.py").read())

# By default, OrbElemSubset considers a trajectory to be parabolic if the
# absolute value of its specific energy is at most 10^-6 J/kg. This requires
# an extremely precise velocity.
vehicle.trans_init.velocity = [0.0, 10827.5308344326, 0.0]
# Use a spherical gravity model; otherwise the trajectory won't remain parabolic
vehicle.grav_control.spherical = True
