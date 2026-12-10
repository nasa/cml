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

# Tests the 1 argument call to disperse_state
#  - P, V, A dispersions will be generated
#  - Only A dispersions will be applied.

# NOTE  - setting corr_option to PV to confirm that this has no effect.
#         A dispersion should still be generated and applied.
exec(open("Modified_data/common_input.py").read())

verif.corr_state.corr_option = trick.cml.CorrelatedStateDispersion.CORRELATED_PV
verif.disperse_a = True
log_att()
