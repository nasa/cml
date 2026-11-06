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

exec(open("RUN_01_parallel_tanks/input.py").read())
# NOTE - messages at dyn_mass_string.cc:131 picked up by unit-test

#pick up error at dynamic_mass_group.cc:68
mass_test.group.add_string_to_group( mass_test.string)

# pick up error at dynamic_mass_group.cc:354
mass_test.group.add_mass_to_group( mass_test.tank_a)

# pick up error at dynamic_mass_string.cc:237
mass_test.string.add_mass_to_string( mass_test.tank_a)
