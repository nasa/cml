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

# Purpose: Fire off logging for all data record groups at simulation termination time

exec(open("RUN_common/input.py").read())

trick_logging_verif.dr_groups.disable("group2_verif")

trick.add_read(5.5,"""
trick_logging_verif.dr_groups.log_now()
""")
