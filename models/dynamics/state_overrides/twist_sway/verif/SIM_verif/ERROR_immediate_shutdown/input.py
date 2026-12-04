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

# The close-out time is set after it has already passed
exec(open("RUN_00_baseline/input.py").read())
print( "\n"
"*********************************************************************\n"
"Error - step-function with immediate shutdown.\n"
"*********************************************************************")
trick.add_read(3,"ts_so.ts.set_end_time(1)")
dr_group.set_cycle(1)
trick.stop(5)
