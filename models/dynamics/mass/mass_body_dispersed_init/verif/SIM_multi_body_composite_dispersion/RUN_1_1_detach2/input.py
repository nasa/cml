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

# This run tests the case where composite-properties are set on body-1 by
# adjusting the core properties of the same body.
# The instruction is provided to set the mass properties with body-2 detached.
# Body-2 is then re-attached so the end result for the composite-properties of
# body-1 should not match those specified.
# However, because the composite properties are set on body-1 while nothing is
# attached to it, body-1 should pick up core properties equal to those
# specified as its composite-properties.

# Thus we specify these values for composite-properties and expect them to copy
# into core-properties.
# mass:      1.5
# position: [1.1,  0.2,  0.3]
# inertia:  [ 2.1,  0.2, -0.3]
#           [ 0.2,  2.9,  0.1]
#           [-0.3,  0.1,  4.5]
from Modified_data.setup import env_setup
env_setup(so, dynamics)
so.adjust_1.detach_sub_tree = so.body[2]

so.adjust_1.nominal.mass =1.5
so.adjust_1.nominal.position = [ 1.1, 0.2,  0.3]
so.adjust_1.nominal.inertia = [[ 2.1, 0.2, -0.3],
                               [ 0.2, 2.9,  0.1],
                               [-0.3, 0.1,  4.5]]

so.adjust_1.adjustable_body = so.body[1]
dynamics.dyn_manager.add_body_action( so.adjust_1)
