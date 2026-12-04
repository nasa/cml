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
exec(open("Log_data/log_vent_params.py").read())
log_full_params()

# section 4.2.5 -- initialization
# 5. Consolidate force-magnitude, impulse-magnitude, and duration
#   A. If duration has been set:
#     i. If force-magnitude has been set
#       a. If impulse-magnitude has been set and the vent is in impulse mode,
#          the duration is generated from the force-magnitude and
#          impulse-magnitude

ventset_obj.extra_vent.set_force_magnitude(3)
ventset_obj.extra_vent.unset_flowrate()
ventset_obj.extra_vent.set_impulse_magnitude(9)
ventset_obj.extra_vent.set_duration(2)

ventset_obj.copy_parameters(ventset_obj.extra_vent)
print("\n"
"***************************************************************************\n"
"Pre-init settings:\n"
"force_magnitude   : %lf N\n"
"impulse_magnitude : %lf Ns\n"
"duration          : %lf s\n"
"***************************************************************************\n"
%(ventset_obj.force_magnitude,
  ventset_obj.impulse_magnitude,
  ventset_obj.duration))


trick.add_read(0.0, '''
ventset_obj.copy_parameters(ventset_obj.extra_vent)
print("\\n"
"***************************************************************************\\n"
"Post-init settings:\\n"
"force_magnitude   : %lf N\\n"
"impulse_magnitude : %lf Ns\\n"
"duration          : %lf s\\n"
"***************************************************************************\\n"
%(ventset_obj.force_magnitude,
  ventset_obj.impulse_magnitude,
  ventset_obj.duration))
''')
trick.stop(0)
