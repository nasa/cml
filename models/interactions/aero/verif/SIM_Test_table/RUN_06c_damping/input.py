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

# Include damping terms and their uncertainties.
# Note - see RUN_14* for case with damping and no uncertainties
# Without dispersions active, this should do nothing,  match RUN_01c.
aero.table_XYZ.include_diagonal_damping_terms = True
aero.table_XYZ.include_off_diagonal_damping_terms = True
exec(open( "RUN_06_baseline_no_damping/input.py").read())
