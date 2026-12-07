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

# This run tests the case where composite-properties are set on body_1 by
# adjusting the core properties of the same body.
# This is used as a comparison for the test of setting the same values on a
# partial mass-tree in RUN_1_1_detach0 and RUN_1_1_detach2

# The composite-properties specified in setup_1_1 should generate
# the following core-properties for body-1:
# mass:      1.5
# position: [1.1,  0.2,  0.3]
# inertia:  [ 2.1,  0.2, -0.3]
#           [ 0.2,  2.9,  0.1]
#           [-0.3,  0.1,  4.5]
from Modified_data.setup import setup_1_1
setup_1_1(so, dynamics)
