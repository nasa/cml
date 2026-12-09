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

# Check the application of an impulse
exec(open("Modified_data/env_setup.py").read())
exec(open("Log_data/log_vents.py").read())
log_add_state()

# Move the vent off-axis to generate an impulsive moment.
ventset_obj.set_2_tanks.get_vent(1).location[0] = 1.0

trick.add_read(1,"""
print("\\n"
"***************************************************************************\\n"
"vent-body is root-body : %d\\n"
"***************************************************************************\\n"
%ventset_obj.vent_body.is_root_body())
ventset_obj.set_2_tanks.start_vent(1)
""")
trick.stop(3)
