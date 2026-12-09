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

# RUN_02_ErrorChecking - These inputs test the cases of relative position and
# velocity vector alignment.
# Also tests the handling of a zero relative position or velocity vectors.

exec(open("RUN_01_Geometric/input.py").read())
frame.framework.data_file_name = "Unit_test_data/geom_data02.txt"
trick.stop(4)

print("***************************************************************")
print("Set originating frame to NULL")
print("***************************************************************")
frame.pointing_ref_frame.set_originating_frame(None)

print("***************************************************************")
print("Set target frame to NULL")
print("***************************************************************")
frame.pointing_ref_frame.set_target_frame(None)


print("\n\n***************************************************************")
print("Unscheduled jobs warnings, ignore.")
print("***************************************************************")

trick.add_read(0,'''
print("")
print("")
print("***************************************************************")
print("t=0.0 Reset originating frame specification")
print("***************************************************************")
frame.pointing_ref_frame.set_originating_frame(None)

print("")
print("***************************************************************")
print("t=0.0 Reset target frame specification")
print("***************************************************************")
frame.pointing_ref_frame.set_target_frame(None)

print("")
print("***************************************************************")
print("t=1.0 Proximity warning (orientation retained, ang rate zeroed)")
print("***************************************************************")
''')

trick.add_read(2.5,'''
print("")
print("***************************************************************")
print("t=3.0 Alignment warning (y-axis retained from t=2.0)")
print("***************************************************************")
''')

trick.add_read(3.5,'''
print("")
print("***************************************************************")
print("t=4.0 Alignment warning (z-axis retained)")
print("***************************************************************")
''')
