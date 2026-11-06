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

exec(open("RUN_pos_TransInit_vel_TransInit/input.py").read())
exec(open("Modified_data/correlation_setup.py").read())

vehicle.state_initialize.correlation.corr_base_frame_name = 'Earth.pfix'
vehicle.state_initialize.trans_init.reference_ref_frame_name = 'Earth.inertial'
vehicle.state_initialize.rot_init.reference_ref_frame_name = 'Earth.inertial'

earth.planet.pfix.state.rot.T_parent_this[0][0] = 1.0
earth.planet.pfix.state.rot.T_parent_this[1][1] = -1.0
earth.planet.pfix.state.rot.T_parent_this[2][2] = -1.0

earth.planet.pfix.state.rot.Q_parent_this.scalar = 0.0
earth.planet.pfix.state.rot.Q_parent_this.vector[0] = 1.0
earth.planet.pfix.state.rot.Q_parent_this.vector[1] = 0.0
earth.planet.pfix.state.rot.Q_parent_this.vector[2] = 0.0