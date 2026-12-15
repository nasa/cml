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

exec(open("RUN_02_interp/input.py").read())

#Set suppression level high enough to Inform() messages
trick.cml.message.set_publish_level (trick.cml.message.Inform)

# pick up initialization warn regarding non-interoplation when data is present
#  warnings specified at dynamic_mass_body_interpolation.cc:417, called from
#  lines 82, 94, 106, 118, 130, 142, 154
mass_test.add_poi_data()
mass_test.tank.dynamic_properties.interpolation.set_interp_position_master(False)
mass_test.tank.dynamic_properties.interpolation.set_interp_inertia_master(False)

# pick up inform at dynamic_mass_body_interpolation.cc:71
trick.add_read(0,"""
mass_test.tank.dynamic_properties.interpolation.initialize()
""")
