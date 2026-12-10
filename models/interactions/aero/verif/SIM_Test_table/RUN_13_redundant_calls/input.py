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

# should result in the executive returning immediately.
exec(open("RUN_02_example_table/input.py").read())
trick.cml.message.set_publish_level (trick.cml.message.Inform)
trick.add_read(0.0, """
print('************ Redundant request to change to "example_table" **********')
aero.interface.executive.change_table('example_table')

print('************ Request to re-initialize "example_table" **********')
print('NO MESSAGE')
aero.example_table.initialize()

print('************ Request to change type of "example-table" **********')
aero.example_table.set_table_type( trick.cml.AeroTableSetBase.AYN)

print('************ Request to initialize "empty_table" **********')
aero.empty_table.initialize()
""")
trick.stop(0)
