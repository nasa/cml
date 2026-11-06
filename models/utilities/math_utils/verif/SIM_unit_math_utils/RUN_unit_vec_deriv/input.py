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

exec(open("Log_data/log_math_utils.py").read())
log_unit_vec_deriv()
mutil_verif.test_unit_vec_deriv = True

mutil_verif.framework.data_file_name = "Unit_test/vector_unit_deriv_data.txt"
mutil_verif.framework.vars_file_name = "Unit_test/vector_variables.txt"

print("\n"
"*********************************************************************\n"
"Error message x2: vector is a zero-vector; no unit vector definable.\n"
"*********************************************************************\n")

trick.stop(10)
