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


ventset_obj.extra_vent.set_force_vector([0,2,0])
ventset_obj.extra_vent.set_force_magnitude(1)
ventset_obj.extra_vent.set_impulse_vector([2,0,0])
ventset_obj.extra_vent.set_impulse_magnitude(1)
ventset_obj.copy_parameters(ventset_obj.extra_vent)
print("\n"
"***************************************************************************\n"
"Error messages (x4) about overconstrained:\n"
" - force magnitude\n"
" - direction\n"
" - force vector\n"
" - impulse vector\n"
"***************************************************************************")


trick.add_read(0,"""
print("\\n"
"***************************************************************************\\n"
"Pre-init values:\\n"
"direction         : [%lf, %lf, %lf] \\n"
"force             : [%lf, %lf, %lf] N\\n"
"impulse           : [%lf, %lf, %lf] Ns\\n"
"force-magnitude   : %lf N\\n"
"impulse-magnitude : %lf Ns\\n"
"***************************************************************************\\n"
%(ventset_obj.direction[0], ventset_obj.direction[1], ventset_obj.direction[2],
  ventset_obj.force[0], ventset_obj.force[1], ventset_obj.force[2],
  ventset_obj.impulse[0], ventset_obj.impulse[1], ventset_obj.impulse[2],
  ventset_obj.force_magnitude,
  ventset_obj.impulse_magnitude))

ventset_obj.copy_parameters(ventset_obj.extra_vent)
print("\\n"
"***************************************************************************\\n"
"Post-init consolidated values:\\n"
"direction         : [%lf, %lf, %lf] \\n"
"force             : [%lf, %lf, %lf] N\\n"
"impulse           : [%lf, %lf, %lf] Ns\\n"
"force-magnitude   : %lf N\\n"
"impulse-magnitude : %lf Ns\\n"
"***************************************************************************\\n"
%(ventset_obj.direction[0], ventset_obj.direction[1], ventset_obj.direction[2],
  ventset_obj.force[0], ventset_obj.force[1], ventset_obj.force[2],
  ventset_obj.impulse[0], ventset_obj.impulse[1], ventset_obj.impulse[2],
  ventset_obj.force_magnitude,
  ventset_obj.impulse_magnitude))
""")
trick.stop(0)

