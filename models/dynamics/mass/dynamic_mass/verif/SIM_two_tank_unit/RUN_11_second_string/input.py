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

# This tests the late addition of a second string.  It should pass silently and
# produce no effect on output data, so data should match that from
# RUN_01_parallel_tanks.
# It also calls DynamicMassString's get_body_collection_size() method for code
# coverage.
exec(open("RUN_01_parallel_tanks/input.py").read())

trick.add_read(1.0,"""
mass_test.group.add_string_to_group( mass_test.second_string)
mass_test.second_string.add_mass_to_string( mass_test.tank_a)
# code coverage for DynamicMassString::get_body_collection_size() method
ret = mass_test.second_string.get_body_collection_size()
print("second_string.get_body_collection_size() returned "+str(ret))
""")
