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

# Purpose: Enable data record group1, set with a large logging period, adjust
# logging period mid-step. Logging frequency changes are not applied until
# the next scheduled logging operation, which will be at t=4.0s.
exec(open("RUN_common/input.py").read())

trick_logging_verif.dr_groups.disable("group2_verif")
trick_logging_verif.dr_groups.set_cycle(2.0)

trick.add_read(3.0,"trick_logging_verif.dr_groups.set_cycle(0.1, 'group1_verif')")
