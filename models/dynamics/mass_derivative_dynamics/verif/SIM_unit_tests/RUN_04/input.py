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
# y-axis offset from the x-axis while it is spinning about the y- and z-axes.
# Because the mass motion is in the x-y plane, there is an x-y cross-coupling
# in the delta-inertia that should produce a torque about the x-axis of
# magnitude (xy)_N - (xy)_P = 20 - 0 = 20.
# There is no angular velocity on the x-axis, so the cross-coupling does not
# affect the torque on the y-axis, which should therefore match the "99" from
# RUN_02.
# The torque on the z-axis should match the "103" from RUN_03 because there is
# no cross-coupling associated with the z-axis.
exec(open( "RUN_01/input.py").read())
test.R_nozzle = [10,2,0]
test.body.composite_body.state.rot.ang_vel_this = [0,1,1]
