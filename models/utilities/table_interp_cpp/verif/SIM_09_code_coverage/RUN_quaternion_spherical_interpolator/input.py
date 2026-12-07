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

# Covers q_delta_s < 0.0 check in QuaternionSphericalInterpolator::update()
#    Defines two quaternions so that q_delta_s is negative
code_coverage.qsi.quat_0.scalar = 0.5;
code_coverage.qsi.quat_0.vector[0] = 0.5;
code_coverage.qsi.quat_0.vector[1] = 0.5;
code_coverage.qsi.quat_0.vector[2] = 0.5;
code_coverage.qsi.quat_1.scalar = 0.5;
code_coverage.qsi.quat_1.vector[0] = -0.5;
code_coverage.qsi.quat_1.vector[1] = -0.5;
code_coverage.qsi.quat_1.vector[2] = -0.5;
code_coverage.qsi.frac = 0.5
code_coverage.q_delta_s()

trick.stop(0)