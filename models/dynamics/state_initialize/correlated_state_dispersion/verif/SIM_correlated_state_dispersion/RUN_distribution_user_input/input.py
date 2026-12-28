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

exec(open("RUN_distribution_Gaussian/input.py").read())
verif.corr_state.dispersion_distribution = trick.cml.CorrelatedStateDispersion.UserInput
verif.corr_state.user_specified_distribution[0] = 0.1
verif.corr_state.user_specified_distribution[1] = 0.2
verif.corr_state.user_specified_distribution[2] = 0.3
verif.corr_state.user_specified_distribution[3] = 0.4
verif.corr_state.user_specified_distribution[4] = 0.5
verif.corr_state.user_specified_distribution[5] = 0.6
verif.corr_state.user_specified_distribution[6] = 0.7
verif.corr_state.user_specified_distribution[7] = 0.8
verif.corr_state.user_specified_distribution[8] = 0.9
