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

exec(open( "input_common.py").read())

test_data = [ #altitude
               1,   2,   3,   4,   5,
              # North:
              10,  20,  30,  40,  50,
              # East:
              20,  10,   0, -10, -20,
              # Down:
              -1,   0,   1,   2,   3]

test.wind.assign_component_data( test_data, 3, 5)
