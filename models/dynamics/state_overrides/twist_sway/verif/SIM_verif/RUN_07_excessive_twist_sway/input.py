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

# The amplitudes of the perturbations grow to be larger than the hight of the
# rocket, which is not physically possible.
exec(open("RUN_00_baseline/input.py").read())
print( "\n"
"*********************************************************************\n"
"Error: Twist sway larger than reference length.\n"
"*********************************************************************")
ts_so.ts.params.RocketHeight = 0.1
trick.stop(17)
