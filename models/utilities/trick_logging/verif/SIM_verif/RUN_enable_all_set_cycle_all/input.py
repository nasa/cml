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

# Purpose: Enable all data record groups and change the log cycle for all groups
# halfway through

# Exec disable all RUN to demonstrate enable capabilities
exec(open("RUN_disable_all/input.py").read())

trick_logging_verif.dr_groups.enable_all()

trick.add_read(3.0,"""
trick_logging_verif.dr_groups.set_cycle(0.5)
""")
