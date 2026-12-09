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

# Call TR_param.initialize(double ref_geodetic_altitude, double ref_geodetic_latitude, double ref_longitude)
# with NULL planet pointer.  This will terminate the simulation.
vehicle.state_initialize.TR_param.initialize( 0.0, 0.0, 0.0 )

