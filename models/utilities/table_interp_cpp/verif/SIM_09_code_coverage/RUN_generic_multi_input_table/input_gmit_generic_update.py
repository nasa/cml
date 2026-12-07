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

#  These checks can not be reached under normal conditions.
#     One must use a debugger and set breakpoints to cover the
#     following sections of code
#  Arrives at check for independent variable data points <= 1 in 
#     GenericMultiInputTable::generate_base_values()
#     must use a debugger to set this value to <= 1
#  Arrives at size check for dwell in
#      GenericMultiInputTable::generate_base_values()
#      must use a debugger to set this size > 0.5 * number of interp points
#  Arrives at default case for switch on type of interpolation in
#      GenericMultiInputTable::generate_base_values()
#      must use a debugger to set value out of bounds
#  Arrives at check for output_ptrs_set in 
#      GenericMultiInputTable::precheck_output()
#      must use a debugger to set outpout_ptrs_set = False
#  Arrives at comparison between data_point_size and data_point_weight size
#      in GenericMultiInputTable::precheck_output()
#      must use a debugger to set unequal values
#  Arrives at precheck_output() call in
#      GenericMultiInputTable::generate_output()
#      must use a debugger to set this to false
code_coverage.gmit_generic_update()

trick.stop(0)