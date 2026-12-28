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

exec(open("Modified_data/common_input.py").read())

# Insert specific initial conditions in the Unit_test files:
verif.framework.enabled = True
verif.framework.data_file_name = "Unit_test_data/data.txt"
verif.framework.vars_file_name = "Unit_test_data/a_rotation_variables.txt"

verif.corr_state.pv_covar_frame = trick.cml.CorrelatedStateDispersion.PV_COVAR_LVLH
verif.corr_state.corr_option = trick.cml.CorrelatedStateDispersion.CORRELATED_PV_ATT
verif.disperse_pva_diff_ref_diff_att = True

trick.stop(3)
log_att()