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

# Set the properties for the two created vents in the set_2_tanks vent-set
# and the two independent vents by default.
# Any parameters that should not be set can be "unset" in the appropriate
# testing area.
ventset_obj.set_2_tanks.get_vent(0).name = "set_2_tanks.vent[0]"
ventset_obj.set_2_tanks.get_vent(0).set_force_vector([-8.0, 0.0, 0.0]) # N
ventset_obj.set_2_tanks.get_vent(0).set_flowrate(0.25) # kg/s

ventset_obj.set_2_tanks.get_vent(1).name = "set_2_tanks.vent[1]"
ventset_obj.set_2_tanks.get_vent(1).set_impulse_vector([0.0, -8.0, 0.0]) # N*s
ventset_obj.set_2_tanks.get_vent(1).set_exhaust_speed(32.0) # m/s
ventset_obj.set_2_tanks.get_vent(1).use_impulse_mode()


ventset_obj.extra_vent.name = "extra_vent"
ventset_obj.extra_vent.set_direction([0.0, 0.0, 1.0])
ventset_obj.extra_vent.set_flowrate(0.25) # kg/s
ventset_obj.extra_vent.set_exhaust_speed(16.0) # m/s
ventset_obj.extra_vent.set_duration(2.0) # s
ventset_obj.extra_vent.use_impulse_mode()

ventset_obj.extra_simple_vent.name = "extra_simple_vent"
ventset_obj.extra_simple_vent.set_impulse_magnitude(40.0) # N s
ventset_obj.extra_simple_vent.set_duration(5.0) # s
ventset_obj.extra_simple_vent.set_direction([0.0, 0.0, -1.5]) # Non-unit vector to test for normalization
