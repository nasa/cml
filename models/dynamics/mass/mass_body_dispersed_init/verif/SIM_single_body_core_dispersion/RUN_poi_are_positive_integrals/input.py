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

# This run replicates RUN_absolute, but sets the poi dispersion to represent
# positive integrals. The off diagonal elements of the inertia tensor should
# shift away from the RUN_nominal values in the opposite direction to that
# observed in the RUN_absolute results.
from Modified_data.setup import setup_dispersions
setup_dispersions(mass_body_disp, dynamics)
mass_body_disp.mass_init.poi_are_negative_integrals = False
