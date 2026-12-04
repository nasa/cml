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

# This run tests the effect of releasing the mass along the x-axis while it is
# spinning about the  y- and z-axes.  Because the mass motion is purely x-axis,
# it should have the same delta-inertia effect on the y- and z-axes and the
# torque on both axes should match and have the same component on each axis as
# RUN_01 delta-Inertia ~ (10^2) - (1^2) = 99.
exec(open( "RUN_01/input.py").read())
test.body.composite_body.state.rot.ang_vel_this = [0,1,1]
