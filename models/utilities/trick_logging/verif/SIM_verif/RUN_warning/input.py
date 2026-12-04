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

# Purpose: Elicit a warning with a NULL input to one of the functions
exec(open("RUN_common/input.py").read())

trick_logging_verif.dr_groups.add_to_list(None)
'''
FIXME Turner 2026/02
  These methods were intended to test the receipt of null char pointers
  However, SWIG is getting confused and trying to pass null into
  the std::string reference signature.
  Commenting these options out, leaving this particular code untested.

trick_logging_verif.dr_groups.set_cycle(1.0,None)
trick_logging_verif.dr_groups.log_now(None)
trick_logging_verif.dr_groups.disable(None)
trick_logging_verif.dr_groups.enable(None)
'''
