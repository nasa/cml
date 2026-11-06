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

# This run continues with the scenario where composite-properties are set
# on body_0 by adjusting the core properties of body_2.
# In particular, this run tests the addition of randomly generated
# dispersions to the nominal settings.
from Modified_data.setup import setup_0_2
setup_0_2(so, dynamics)

so.adjust_0.disperse.mass_disp_mag = 0.1
so.adjust_0.disperse.position_disp_mag[0] = 0.1
so.adjust_0.disperse.position_disp_mag[1] = 0.1
so.adjust_0.disperse.position_disp_mag[2] = 0.1
so.adjust_0.disperse.moi_disp_mag[0] = 0.1
so.adjust_0.disperse.moi_disp_mag[1] = 0.1
so.adjust_0.disperse.moi_disp_mag[2] = 0.1
so.adjust_0.disperse.poi_disp_mag[0] = 0.1
so.adjust_0.disperse.poi_disp_mag[1] = 0.1
so.adjust_0.disperse.poi_disp_mag[2] = 0.1
so.adjust_0.disperse.seed_rand = 1
so.adjust_0.random_num_distribution = True
