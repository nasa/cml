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

# This run simply exercises the trivial methods found in simple_vent.hh.

exec(open("Modified_data/env_setup.py").read())
ventset_obj.set_2_tanks.start_vents_at_activation = True
ventset_obj.extra_simple_vent.set_duration(5)
ventset_obj.set_2_tanks.get_vent(0).set_duration(5)

trick.add_read(1,"""
print("\\n"
"**************************************************************************\\n"
"start-time   :  %lf\\n"
"stop-time    :  %lf\\n"
"venting      :  %d\\n"
"flowrate-set :  %d\\n"
"exhaust-set  :  %d\\n"
"**************************************************************************"
%(ventset_obj.extra_simple_vent.get_start_time(),
  ventset_obj.extra_simple_vent.get_stop_time(),
  ventset_obj.extra_simple_vent.is_venting(),
  ventset_obj.extra_simple_vent.flowrate_is_set(),
  ventset_obj.extra_simple_vent.exhaust_speed_is_set()))
""")
trick.stop(1)
