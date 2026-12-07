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
log_matrices()

mutil_verif.framework.data_file_name = "Unit_test/matrix_algebra_data.txt"
mutil_verif.framework.vars_file_name = "Unit_test/matrix_algebra_variables.txt"

mutil_verif.test_matrices = True

print("\n"
"************************************************************************\n"
"Error -- Invalid starting indices for submatrix extraction. \n"
"         Cannot extract submatrix. \n"
"************************************************************************")

print("\n"
"************************************************************************\n"
"Error -- Invalid starting indices for submatrix insertion. \n"
"         Cannot insert submatrix. \n"
"************************************************************************")

print("\n"
"************************************************************************\n"
"Error -- Invalid matrix for inverse computations\n"
"         cholesky decomposition fails, followed by inverse computation\n"
"************************************************************************")

trick.stop(4)
