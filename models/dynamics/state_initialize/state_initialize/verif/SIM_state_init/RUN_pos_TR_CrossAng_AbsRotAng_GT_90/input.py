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

# Reference position vector:  North pole
# Target position vector:      On equator at 0 deg longituide
# Cross angle:                180 deg --> Position vector will be rotated along the great circle with 0 deg longitude
# Range angle:                 30 deg --> Position vector will be rotated to a latitude of -30 deg
# Position should end up with -30 deg latitude and 0 deg longitude
#
# From an off-line Matlab script, the position should be:
#   position = [ +5.624567489958965e+06, +0.000000000000000e+00, -3.247345554403026e+06]

vehicle.state_initialize.position_input_data_type        = trick.cml.StateInitialize.TR_GeodAlt_RngAng_CrossAng_AbsRotAng_GT_90
vehicle.state_initialize.ref_point_altitude              = 0.0
vehicle.state_initialize.ref_point_latitude              = trick.attach_units("degree", 90.0)
vehicle.state_initialize.ref_point_longitude             = 0.0

vehicle.state_initialize.TR_param.target_point_altitude  = 0.0
vehicle.state_initialize.TR_param.target_point_latitude  = 0.0
vehicle.state_initialize.TR_param.target_point_longitude = 0.0

vehicle.state_initialize.TR_geodetic_altitude            = trick.attach_units("ft", 400000.0)
vehicle.state_initialize.TR_theta_Rng                    = trick.attach_units("degree", 30.0)
vehicle.state_initialize.TR_phi_Cross                    = 0.0

vehicle.state_initialize.position = [0.0, 0.0, 0.0]
