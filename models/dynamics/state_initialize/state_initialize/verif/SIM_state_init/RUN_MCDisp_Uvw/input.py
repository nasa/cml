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

# Test using orbital parameters for the initialization
exec(open("RUN_pos_Orbit_vel_Orbit/input.py").read())

vehicle.state_initialize.monte_carlo_dispersion.disperse_pv = True
vehicle.state_initialize.monte_carlo_dispersion.position_dispersion = [ 1, 2, 3]
vehicle.state_initialize.monte_carlo_dispersion.velocity_dispersion = [-1,-2,-3]
vehicle.state_initialize.monte_carlo_dispersion.frame = \
                                             trick.cml.MonteCarloStateDispersion.UVW
