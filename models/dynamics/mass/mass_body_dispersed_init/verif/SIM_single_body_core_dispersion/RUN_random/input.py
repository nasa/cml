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

from Modified_data.setup import env_setup
env_setup(mass_body_disp, dynamics)

mass_body_disp.mass_init.disperse.mass_disp_mag = 0.5
mass_body_disp.mass_init.disperse.position_disp_mag[0] = 0.5
mass_body_disp.mass_init.disperse.position_disp_mag[1] = 0.5
mass_body_disp.mass_init.disperse.position_disp_mag[2] = 0.5
mass_body_disp.mass_init.disperse.moi_disp_mag[0] = 0.5
mass_body_disp.mass_init.disperse.moi_disp_mag[1] = 0.5
mass_body_disp.mass_init.disperse.moi_disp_mag[2] = 0.5
mass_body_disp.mass_init.disperse.poi_disp_mag[0] = 0.5
mass_body_disp.mass_init.disperse.poi_disp_mag[1] = 0.5
mass_body_disp.mass_init.disperse.poi_disp_mag[2] = 0.5

mass_body_disp.mass_init.disperse.seed_rand = 1

mass_body_disp.mass_init.random_num_distribution = True
