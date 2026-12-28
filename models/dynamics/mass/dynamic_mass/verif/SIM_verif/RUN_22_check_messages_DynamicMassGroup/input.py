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

#Set suppression level high enough to see Inform() messages
trick.cml.message.set_publish_level (trick.cml.message.Inform)

# pick up error at dynamic_mass_group.cc:117
vehicle.group_alt.initialize()

# pick up inform at dynamic_mass_group.cc:107
vehicle.group_alt.disable()
vehicle.group_alt.initialize()

# pick up warn at dynamic_mass_group.cc:268
# Test twice to ensure we only get 1 message
vehicle.group_alt.series_flow(1,2)
vehicle.group_alt.series_flow(1,2)

# This was copied from RUN_08_dry_mass. Testing the scenario
# when "revert_dry_mass_config()" is called without previously
# calling "initiate_dry_mass_config()". Expect an error!
trick.add_read(2.0,"""
vehicle.tanks[0].dynamic_properties.mass_consumed_step = 1.23

# do not call "initiate_dry_mass_config()" to
# pick up error at dynamic_mass_group.cc::392
#vehicle.group.initiate_dry_mass_config()

vehicle.group.revert_dry_mass_config()
""")
