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
" Error: 3 Attempts to initialize the LvlhSepState using the external Lvlh\n"
"        frame. They all fail because the external Lvlh frame has not been\n"
"        configured for use.\n"
" Attempt 1: Uses the correct initialize method, but the LVLH is\n"
"            insufficiently configured. 1 Error message\n"
" Attempt 2: Uses one of the initialize methods for configuring the\n"
"            internal LVLH frame; passes on to the correct initialize\n"
"            method where initialization fails for the same reason as in\n"
"            Attempt 1. 2 error messages.\n"
" Attempt 3: Uses the other of the initialize methods for configuring the\n"
"            internal LVLH frame; passes on to the correct initialize\n"
"            method where initialization fails for the same reason as in\n"
"            Attempt 1. 2 error messages.\n"
"**************************************************************************\n")
test_sep.check_init_errors = True
#sep_state_3.initialize( dynamics.dyn_manager,
#                                 test_sep.subject.composite_body)
trick.stop(0)
