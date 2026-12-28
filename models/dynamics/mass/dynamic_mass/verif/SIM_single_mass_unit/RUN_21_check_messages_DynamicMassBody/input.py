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

exec(open("RUN_01_straight/input.py").read())

#Set suppression level high enough to see Inform() messages
trick.cml.message.set_publish_level (trick.cml.message.Inform)

# pick up initialization inform at dynamic_mass_body.cc:77
# mass_test.tank.interp_enabled = False
# Note - this should be automatic, and it is.

# Deliberately fault the interpolation model
# pick up the error at dynamic_mass_body.cc:188
trick.add_read(5,"""
mass_test.tank.interp_enabled = True
mass_test.tank.dynamic_properties.interpolation.table_lookup_set.unsubscribe()
""")
