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

# A test that more realistically sets the frequency of slow perturbations.
# Because the slow parallel magnitude dominates over the fast parallel
# magnitude, the total perturbation follows a tight oscillation about the
# gradual changes of the slow perturbation.
# By having the slow perturbations spaced further apart, having a large
# difference ebtween the two periods provides a fast beating on top of a
# slow underlying perturbation.
exec(open("RUN_01c_GrowDecay/input.py").read())
ts_so.ts.params.taul = 60
ts_so.ts.params.delta_T2_max = 150
ts_so.ts.params.delta_T2_min = 120
