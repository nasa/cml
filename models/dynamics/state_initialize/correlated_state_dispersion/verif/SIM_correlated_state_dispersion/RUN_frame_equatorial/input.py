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

exec(open("RUN_frame_inertial/input.py").read())
verif.corr_state.pv_covar_frame = trick.cml.CorrelatedStateDispersion.PV_COVAR_R_DEC_RA_V_FP_AZ

verif.corr_state.covariance[0][1] = 0.0
verif.corr_state.covariance[1][0] = 0.0
verif.corr_state.covariance[1][1] = 0.5/(6800000*6800000)
verif.corr_state.covariance[2][2] = 0.5/(6800000*6800000)
verif.corr_state.covariance[4][4] = 0.5/(8000*8000)
verif.corr_state.covariance[5][5] = 0.5/(8000*8000)
