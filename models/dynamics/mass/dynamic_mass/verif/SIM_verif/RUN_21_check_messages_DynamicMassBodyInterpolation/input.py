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

exec(open("RUN_01_nominal/input.py").read())

# pick up inform at dynamic_mass_body_interpolation.cc:64
vehicle.tanks[0].dynamic_properties.interpolation.initialize()

# pick up the no-table-available initialization warnings resulting from lines:
#  88, 100, 112, 124, 136, 148, 160, 172, 184
vehicle.add_mass_data()
