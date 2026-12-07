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

# Purpose:
# - Change the log cycle of a group
#     change group1 to 0.5s
# - Insert an unscheduled logging event for an active group
#     insert group1 logging at t = 3.75 s
# - Insert a one-of-a-kind logging event for a disabled group
#     insert group2 logging at t = 5.5 s
# - Verify behavior when log_now is called twice at the same timestamp
#     insert another group2 logging at t = 5.5 s
exec(open("RUN_common/input.py").read())

trick_logging_verif.dr_groups.set_cycle(0.5,"group1_verif")
trick.add_read(3.75,"""
trick_logging_verif.dr_groups.log_now("group1_verif")
""")

trick_logging_verif.dr_groups.disable("group2_verif")
trick.add_read(5.5,"""
trick_logging_verif.dr_groups.log_now("group2_verif")
trick_logging_verif.dr_groups.log_now("group2_verif")
""")
