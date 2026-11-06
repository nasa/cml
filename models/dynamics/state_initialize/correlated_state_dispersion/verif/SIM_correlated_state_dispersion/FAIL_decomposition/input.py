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

# Trigger the "Decomposition failed" fail() in
# CorrelatedStateDispersion::generate_dispersions
exec(open("Modified_data/common_input.py").read())
verif.disperse_pv = True

verif.corr_state.covariance[0][0] = 5
verif.corr_state.covariance[1][0] = 0
verif.corr_state.covariance[0][1] = 0
verif.corr_state.covariance[1][1] = -9
verif.corr_state.covariance[2][0] = 1
verif.corr_state.covariance[0][2] = 6
verif.corr_state.covariance[2][1] = 1
verif.corr_state.covariance[1][2] = 7
verif.corr_state.covariance[2][2] = 8
verif.corr_state.covariance[3][0] = 10
verif.corr_state.covariance[3][1] = -7
verif.corr_state.covariance[3][2] = 0
verif.corr_state.covariance[0][3] = 0
verif.corr_state.covariance[1][3] = -9
verif.corr_state.covariance[2][3] = 0
verif.corr_state.covariance[3][3] = -10
verif.corr_state.covariance[4][0] = -6
verif.corr_state.covariance[4][1] = -9
verif.corr_state.covariance[4][2] = 0
verif.corr_state.covariance[4][3] = 0
verif.corr_state.covariance[0][4] = 0
verif.corr_state.covariance[1][4] = 0
verif.corr_state.covariance[2][4] = 0
verif.corr_state.covariance[3][4] = 0
verif.corr_state.covariance[4][4] = 15
