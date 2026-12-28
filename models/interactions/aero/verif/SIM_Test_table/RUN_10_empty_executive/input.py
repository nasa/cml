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

exec(open("input_common.py").read())
trick.cml.message.set_publish_level (trick.cml.message.Inform)
print("******** Initialize empty-executive without any tables *******")
aero.empty_executive.initialize()

aero.empty_executive.subscribe()

print("******** Try to add a NULL table *******")
aero.empty_executive.add_table(None)

print("******** Try to specify usage of a nonexistent table *******")
aero.empty_executive.change_table(2)


print("******** Try to specify usage of a nonexistent table *******")
aero.empty_executive.change_table("junk")

# Add a real table to the executive and try to initialize again
print("******** Add a real table and initialize *******")
aero.empty_executive.add_table(aero.example_table)
#aero.empty_executive.load_all_tables_at_init = True
aero.empty_executive.initialize()

print("******** Try to specify usage of a nonexistent table *******")
aero.empty_executive.change_table(2)

print("******** Try to specify usage of a nonexistent table *******")
aero.empty_executive.change_table("junk")

print("******** Specify changeover to current table by index (no effect) *******")
aero.empty_executive.change_table(0)

print("******** Specify changeover to current table by name (no effect) *******")
aero.empty_executive.change_table("example_table")

print("******** Specify changeover to current table by reference (no effect) *******")
aero.empty_executive.change_table(aero.example_table)

# Check no action on redundant initailization call:
print("******** Send initialize instruction again *******")
aero.empty_executive.initialize()

print("******** Add table again *******")
aero.empty_executive.add_table(aero.example_table)

print("******** Add empty table with same name (2 message, there are 2 tables with this name) *******")
aero.empty_executive.add_table(aero.empty_table)



print("\n********* END OF TESTS **********\n")
aero.interface.disable()
trick.stop(0)

