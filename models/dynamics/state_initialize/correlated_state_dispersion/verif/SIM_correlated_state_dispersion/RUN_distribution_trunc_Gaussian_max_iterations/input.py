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
# Test the "Limit too small for TruncatedGaussian" error in CorrelatedStateDispersion::generate_dispersions
verif.corr_state.dispersion_distribution = trick.cml.CorrelatedStateDispersion.TruncatedGaussian
verif.corr_state.sigma_limit = 0.01

print(\
'\n****************************************************************************\n' \
'Error follows:\n' \
'Attempt to truncate the Gaussian fails within the specified max number of tries.\n' \
'Recovery is to switch to a Uniform distribution\n' \
'****************************************************************************\n')
