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
ventset_obj.set_2_tanks.get_vent(0).set_duration(2)

print("\n"
"**********************************************************************\n"
"Error(x2): cannot start a vent with unset parameters (impulse mode)\n"
"**********************************************************************")
trick.add_read(0, """
ventset_obj.extra_vent.unset_impulse_magnitude()
ventset_obj.set_2_tanks.start_vents()

ventset_obj.extra_vent.unset_exhaust_speed()
ventset_obj.set_2_tanks.start_vents()
""")

trick.add_read(1, """
print("\\n"
"**********************************************************************\\n"
"Error(x2): cannot start a vent with unset parameters (dynamic mode)\\n"
"**********************************************************************")
ventset_obj.extra_vent.set_exhaust_speed(10)
ventset_obj.extra_vent.use_dynamic_mode()
ventset_obj.extra_vent.unset_force_magnitude()
ventset_obj.set_2_tanks.start_vents()

ventset_obj.extra_vent.unset_flowrate()
ventset_obj.set_2_tanks.start_vents()

""")
trick.stop(1)

