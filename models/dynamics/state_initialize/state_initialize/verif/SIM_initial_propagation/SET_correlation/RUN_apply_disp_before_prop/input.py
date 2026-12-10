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

exec(open("SET_forward_8x8_Earth_only/RUN_verif_6000/input.py").read())
test.state_init.correlation.dispersion_distribution = trick.cml.CorrelatedStateDispersion.Constant
test.state_init.correlation.corr_option = trick.cml.CorrelatedStateDispersion.CORRELATED_PV_ATT
test.state_init.correlation.sigma_limit = 2.0
test.state_init.correlation.covariance[0][0] = 100
test.state_init.correlation.covariance[1][1] = 1
test.state_init.correlation.covariance[2][2] = 0.01

test.state_init.correlation.covariance[3][3] = 100
test.state_init.correlation.covariance[4][4] = 1
test.state_init.correlation.covariance[5][5] = 0.01

test.state_init.correlation.covariance[6][6] = 100
test.state_init.correlation.covariance[7][7] = 1
test.state_init.correlation.covariance[8][8] = 0.01

test.state_init.correlation.covariance[0][1] = 9
test.state_init.correlation.covariance[1][0] = 9
