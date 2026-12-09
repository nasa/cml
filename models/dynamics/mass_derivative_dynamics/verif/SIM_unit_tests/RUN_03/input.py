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

# This run tests the effect of releasing the mass at a point with a slight
# y-axis offset from the x-axis while it is spinning about the z-axis.
# Because the mass motion is purely in the x-y plane and the angular velocity
# is along the z-axis, the torque should be oriented along the z-axis.
# delta-Inertia ~ ((10^2) + (2^2) - (1^2) = 103.
exec(open( "RUN_01/input.py").read())
test.R_nozzle = [10,2,0]
