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

exec( open("Modified_data/env_setup.py").read())
test.framework_provides_R3 = False
test.framework.enabled = False
test.params_in.Lambda = 1.1
test.params_in.theta_Rng = 1.0
test.params_in.Vmag = 1
test.tr_params_to_R3.set_planet(None)
trick.stop(0)
