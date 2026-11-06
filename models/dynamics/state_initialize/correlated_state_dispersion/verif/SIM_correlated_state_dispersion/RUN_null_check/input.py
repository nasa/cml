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

exec(open("RUN_inertial_pv_PV/input.py").read())
# This will activate a function in S_define that passes null pointers instead
# of position and velocity, triggering the error() in
# CorrelatedStateDispersion::transform_translational_dispersions
print(\
'\n****************************************************************************\n' \
'3 Errors follow, all the same:\n' \
'Attempt to run the model with NULL pointers for the state will fail:\n' \
'1. position is NULL\n' \
'2: velocity is NULL\n' \
'3: position and velocity are NULL.\n'
'****************************************************************************\n')
trick.add_read(0, "verif.null_check()")
trick.stop(0)
