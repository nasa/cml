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

# This run tests the effect of the dry-mass configuration operation.
# With this operation, the composite-body mass can be momentarily set to
# represent the dry-mass of the vehicle (i.e. consumable-mass = 0 for all
# bodies)
# After reverting the configuration, the mass properties should be identical to
# their previous values.
exec(open("RUN_01_nominal/input.py").read())
trick.add_read(2.0,"""
vehicle.tanks[0].dynamic_properties.mass_consumed_step = 1.23
print("Wet mass at t = 2.0")
print("mass: ", vehicle.body.mass.composite_properties.mass)
print("position: ", vehicle.body.mass.composite_properties.position)
print("inertia: ", vehicle.body.mass.composite_properties.inertia)
print("mass_consumed_step", vehicle.tanks[0].dynamic_properties.mass_consumed_step)

vehicle.group.initiate_dry_mass_config()

print("")
print("Dry mass at t = 2.0")
print("mass: ", vehicle.body.mass.composite_properties.mass)
print("position: ", vehicle.body.mass.composite_properties.position)
print("inertia: ", vehicle.body.mass.composite_properties.inertia)
print("mass_consumed_step", vehicle.tanks[0].dynamic_properties.mass_consumed_step)

vehicle.group.revert_dry_mass_config()

print("")
print("Wet mass at t = 2.0")
print("mass: ", vehicle.body.mass.composite_properties.mass)
print("position: ", vehicle.body.mass.composite_properties.position)
print("inertia: ", vehicle.body.mass.composite_properties.inertia)
print("mass_consumed_step", vehicle.tanks[0].dynamic_properties.mass_consumed_step)
vehicle.tanks[0].dynamic_properties.mass_consumed_step = 0.0
""")
