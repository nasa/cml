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

exec(open("RUN_02_example_table/input.py").read())

print("\n***** Attempt to initialize the interface before the Atmos-rel-state ******")
aero.interface.initialize()
print("***** activity status = %d" %aero.interface.is_active())
print("*********************************************************")

trick.add_read(0,"""
print("***** Unsubscribe leading to deactivate -- no message ******")
aero.interface.unsubscribe()
print("***** activity status = %d" %aero.interface.is_active())
print("*********************************************************")


print("***** Update while inactive -- no message ******")
aero.interface.update()
print("***** activity status = %d" %aero.interface.is_active())
print("*********************************************************")


print("***** Subscribe while out of domain -- self-deactivates ******")
aero.geodetic_altitude = 1E10
aero.interface.subscribe()
print("***** activity status = %d" %aero.interface.is_active())
print("*********************************************************")

print("***** Disable and try to initialize -- no message ******")
aero.interface.disable()
aero.interface.initialize()
print("***** activity status = %d" %aero.interface.is_active())
print("*********************************************************")
""")
trick.stop(0)
