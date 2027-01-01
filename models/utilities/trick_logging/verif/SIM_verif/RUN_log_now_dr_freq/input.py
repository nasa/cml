# Copyright 2027 National Aeronautics and Space Administration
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

# Purpose:
# - Create group3_verif dr_group to log group1 and group2 vars
#     when group3_var changes (which it won't)
# - Call log_now for all groups at t = 1.5s
#     Should log all dr_groups, including group3_verif
# - Call log_now on group3_verif at t = 2.5s
# - Verifies log_now works on non-DR_Always dr_groups
exec(open("RUN_common/input.py").read())

# Unchanging variable
trick_logging_verif.group3_var = 0

# Setup group3 logging dr_group, log group1 and group2 vars
recording_group_name = "group3_verif"
dr_group = trick.DRAscii(recording_group_name)
dr_group.thisown = 0
dr_group.set_cycle(1.0)
dr_group.freq = trick.DR_Changes

dr_group.add_change_variable("trick_logging_verif.group3_var")
dr_group.add_variable("trick_logging_verif.group2_var")
dr_group.add_variable("trick_logging_verif.group1_var")

trick.add_data_record_group(dr_group, trick.DR_Buffer)
trick_logging_verif.dr_groups.add_to_list(dr_group)

trick.add_read(1.5, "trick_logging_verif.dr_groups.log_now()")
trick.add_read(2.5, "trick_logging_verif.dr_groups.log_now('group3_verif')")

trick.stop(3.0)
