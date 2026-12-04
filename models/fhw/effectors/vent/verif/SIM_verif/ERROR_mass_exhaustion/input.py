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

exec(open("Modified_data/env_setup.py").read())
ventset_obj.set_2_tanks.start_vents_at_activation = True


ventset_obj.set_2_tanks.get_vent(0).set_duration(2)

print("\n"
"**********************************************************************\n"
"Error (x3):\n"
"  - cannot vent from an empty tank\n"
"  - cannot complete an impulsive vent from a tank with\n"
"    insufficient propellant.\n"
"**********************************************************************")
# Trigger the "Empty tank" warning in Vent::start_venting
ventset_obj.tank[1].dynamic_properties.consumable_mass = 0.0

# Trigger the "Not enough mass in tank for requested impulse" warning in
# Vent::check_status
ventset_obj.extra_vent.set_impulse_magnitude(10000.0)
trick.stop(0)
