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

# This case tests DynamicMassGroup.cc, lines 419-445, failed lookup path.
exec(open("RUN_01_parallel_tanks/input.py").read())

trick.add_read(1.0, '''
if (mass_test.group.is_body_in_group(mass_test.dummy_body) == False):
  print("'dummy_body' was not found AS EXPECTED in DynamicMassGroup")
else:
  print("'dummy_body' was UNEXPECTELY found in DynamicMassGroup")

if (mass_test.group.is_string_in_group(mass_test.dummy_string) == False):
  print("'dummy_string' was not found AS EXPECTED in DynamicMassGroup")
else:
  print("'dummy_string' was UNEXPECTELY found in DynamicMassGroup")
''')

trick.stop(1)
