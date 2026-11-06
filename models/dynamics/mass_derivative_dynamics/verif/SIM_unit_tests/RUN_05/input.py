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

# This run tests the effect of releasing the mass along the z-axis while it is
# spinning about the z-axis.  Because the propellant is still coming from the
# x-axis, the net effect should be due to internal motion only, producing zero
# force and a small positive torque about the z-axis.
exec(open( "RUN_01/input.py").read())
test.R_nozzle = [0, 0, 10]
