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

print("\n"
"**********************************************************************\n"
"Error (x2): SimpleVent has no flowrate -- setter and getter\n"
"**********************************************************************")
ventset_obj.extra_simple_vent.set_flowrate(1.0)
flowrate = ventset_obj.extra_simple_vent.get_flowrate()
print("\n"
"**********************************************************************\n"
"Error (x2): SimpleVent has no exhaust-speed -- setter and getter\n"
"**********************************************************************")
ventset_obj.extra_simple_vent.set_exhaust_speed(1.0)
exhaust = ventset_obj.extra_simple_vent.get_exhaust_speed()
trick.stop(0)
