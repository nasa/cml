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

# Tests the mismatch -- setting the model to handle PVA
#                       but only passing P and V
# Should generate P,V,A dispersions but only apply P, V dispersions.

exec(open("Modified_data/common_input.py").read())

verif.corr_state.corr_option = trick.cml.CorrelatedStateDispersion.CORRELATED_PV_ATT
verif.disperse_pv = True
log_att()
