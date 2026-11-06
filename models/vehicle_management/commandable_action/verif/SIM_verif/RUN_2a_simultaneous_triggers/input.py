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

exec(open("RUN_1a_simple_sequence/input.py").read())
test.framework.data_file_name = "Unit_test_data/data2.txt"

print ('\n'
'************************************************************************\n'
'ERROR messages (x3):\n'
' act2 cannot process because of act1\n'
' act4 cannot process because of act2\n'
' act3 cannot process because of act4\n'
'************************************************************************')

