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
# - test the detection of an invalid rocket-height at initialization
# - test the reset of the rocket height to an invalid number post-initialization
exec(open("RUN_00_baseline/input.py").read())
ts_so.ts.params.RocketHeight = 0.0

print('\n'
'*****************************************************************************\n'
' Invalid rocket-height at initialization:\n'
' Follow-up that activation is pending initialization\n'
'*****************************************************************************')

trick.add_read(1,"""
print('\\n'
'*****************************************************************************\\n'
' Invalid rocket-height post-initialization:\\n'
'*****************************************************************************')
ts_so.ts.params.RocketHeight = 10.0
ts_so.ts.initialize(300)
ts_so.ts.params.RocketHeight = 0.0
""")

trick.stop(1)
