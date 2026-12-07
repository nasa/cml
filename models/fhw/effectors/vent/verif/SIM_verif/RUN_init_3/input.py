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
# 3. If force vector has been specified but force magnitude has not, the magnitude is obtained from the vector

ventset_obj.extra_vent.unset_flowrate()
ventset_obj.extra_vent.unset_direction()
ventset_obj.extra_vent.set_force_vector([1.0, 4.0, 8.0])

ventset_obj.copy_parameters(ventset_obj.extra_vent)
print("\n"
"***************************************************************************\n"
"Pre-init settings:\n"
"force             : [%lf, %lf, %lf] N\n"
"force_magnitude   : %lf N\n"
"force-set         : %d\n"
"force-mag-set     : %d\n"
"***************************************************************************\n"
%(ventset_obj.force[0], ventset_obj.force[1], ventset_obj.force[2],
  ventset_obj.force_magnitude,
  ventset_obj.force_set,
  ventset_obj.force_magnitude_set))


trick.add_read(0.0, '''
ventset_obj.copy_parameters(ventset_obj.extra_vent)
print("\\n"
"***************************************************************************\\n"
"Post-init settings:\\n"
"force             : [%lf, %lf, %lf] N\\n"
"force_magnitude   : %lf N\\n"
"force-set         : %d\\n"
"force-mag-set     : %d\\n"
"***************************************************************************\\n"
%(ventset_obj.force[0], ventset_obj.force[1], ventset_obj.force[2],
  ventset_obj.force_magnitude,
  ventset_obj.force_set,
  ventset_obj.force_magnitude_set))
''')
trick.stop(0)
