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

# In this test, the attitude dispersions are specified in the body frame rather
# than in the inertial frame.
# The results should be compared with those form RUN_direction_P_to_T_ref on which
# this is based.

# The consequence should be that the T-mx dispersions should be transposed,
# and then shuffled according to the axis-mapping provided by the original T_mx
# (which represents inertial-to-body):
#     Inertial       Body
#        y            x
#        z            y
#        x            z
# So the dispersions applied to the first row when the covariance is in the
# inertial (REFERENCE) frame should show up in the 3rd column when the
# covariance is in the body frame.
# 2nd row should map to the 1st column
# 3rd row should map to the 2nd column
exec(open("RUN_direction_P_to_T_ref/input.py").read())
verif.corr_state.att_rot_defined = trick.cml.CorrelatedStateDispersion.PerturbedToTrue
verif.corr_state.corr_att_frame = trick.cml.CorrelatedStateDispersion.BODY_FRM
