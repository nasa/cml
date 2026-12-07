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

exec(open("RUN_R3/input.py").read())
test.ref_position = [-8000, 5000, 5000]

# Add in call to compute_pos_vel_from_params() using a non-default value for the input_theta_type
# argument (see the value 1 as the second argument)
trick.add_read(2.5,"""
test.tr_params_to_R3.compute_pos_vel_from_params(test.params_out, 1, [10000,0,0], [0,10000,0])
""")
