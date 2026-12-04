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

print("***********************************************************")
print("****************  TEST: BEFORE INIT ***********************")
print("***********************************************************")

print("**** query whether table is enabled: ****")
print(test.manager.is_table_interp_enabled( test.generic_table))

print("**** query whether dependent is registered with manager: ****")
print(test.is_a_depend())

exec(open("Modified_data/common_input.py").read())

print("*** TEST: Look up an independent using an unregistered name ***")
test.manager.lookup_independent("Bad Name")
print("*** TEST: Look up an independent using an empty name ***")
test.manager.lookup_independent("")

print("***********************************************************")
print("****************  TEST: AFTER INIT ***********************")
print("***********************************************************")
trick.add_read(0,"""
print("**** query whether table is enabled: ****")
print(test.manager.is_table_interp_enabled( test.generic_table))

print("**** query whether dependent is registered with manager: ****")
print(test.is_a_depend())
""")
trick.stop(0.1)
