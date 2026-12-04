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

exec(open("RUN_verif_name/input.py").read())

print("\n"
"**************************************************************************\n"
" Fatal Error, using the initialization routine intended for an instance\n"
" using an external LVLH frame on an instance using an internal LVLH frame\n"
"**************************************************************************\n")
test_sep.sep_state_1.initialize( dynamics.dyn_manager,
                                 test_sep.subject.composite_body)
trick.stop(0)
