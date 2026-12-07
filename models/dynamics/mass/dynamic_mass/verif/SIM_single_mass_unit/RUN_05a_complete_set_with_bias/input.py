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

exec(open("RUN_04_complete_set/input.py").read())
mass_test.tank.dynamic_properties.mass_bias = -1.0
mass_test.tank.dynamic_properties.interpolation.tab_mass_flag = True
mass_test.tank.dynamic_properties.mass_dispersion_flag = True

trick.add_read(0, """
mass_test.tank.dynamic_properties.disperse_mass_properties()
""")
