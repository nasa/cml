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

exec(open("RUN_pos_NED_Geoc/input.py").read())
vehicle.state_initialize.position_input_data_type = trick.cml.StateInitialize.NED_Geodetic
# Purely down dir, should have equal contributions to ECEF/ECI Y-dir and Z-dir
# because of ref_point_latitude, ref_point_longitude.  more specifically
# 7071.1 in each direction
vehicle.state_initialize.position = [0.0, 0.0, 10000]
