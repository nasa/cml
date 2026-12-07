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

# This run provides the nominal mass properties with no adjustment, with the
# specified inertia matrices being interpreted using basis vectors aligned
# with the structure frame. RUN_nominal has the inertia interpreted with basis
# vectors aligned with the body frame.
from Modified_data.setup import env_setup
env_setup(so, dynamics)
for ii in range(3):
  so.mass_init[ii].properties.inertia_spec = trick.MassPropertiesInit.StructCG
