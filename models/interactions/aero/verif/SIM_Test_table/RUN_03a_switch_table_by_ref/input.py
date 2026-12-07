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

# This starts out the same as RUN_02.
# At t=5, it switches over to the data produced by RUN_01c, so should match
# the data from:
#   RUN_02  t < 5
#   RUN_01c t >= 5
exec(open("RUN_02_example_table/input.py").read())
drg2.add_variable("aero.interface.executive.coefficients.CX")
drg2.add_variable("aero.interface.executive.coefficients.CZ")

trick.add_read(4.0, "aero.interface.executive.change_table(aero.table_XYZ)")
trick.stop(6)
