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

# This run tests the specification flag indicating that the inertia tensor 
exec(open("RUN_02_interp/input.py").read())
mass_test.tank.dynamic_properties.interpolation.set_inertia_structural_cg_flag(True)
# do it again to test the return on setting the value to its current value:
mass_test.tank.dynamic_properties.interpolation.set_inertia_structural_cg_flag(True)
