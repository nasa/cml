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

# This run tests the effect of releasing the mass from a point in the y-z plane
# relative to the propellant source while it is rotating on the z-axis.
# This should produce a torque on all 3-axes.
# Note - even though the mass-motion has no x-component, the original
# propellant position has an x-component, so the nozzzle has an x-position, so
# the angular momentum of the released mass has an x-component, so there must
# be an x-axis torque.
exec(open( "RUN_01/input.py").read())
test.R_nozzle = [1, 5, 10]
