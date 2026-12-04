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

dr_group = trick.DRAscii("planet_rel_state")
dr_group.set_cycle(10.0)
dr_group.freq = trick.DR_Always


dr_group.add_variable("planet_rel_state.relstate_name.position_vector_only" )
dr_group.add_variable("planet_rel_state.relstate_name.state.rot.ang_vel_mag")
dr_group.add_variable("planet_rel_state.relstate_direct.position_vector_only" )
dr_group.add_variable("planet_rel_state.relstate_direct.state.rot.ang_vel_mag")

dr_group.add_variable("planet_rel_state.position_mag_name")
dr_group.add_variable("planet_rel_state.position_mag_direct")
dr_group.add_variable("planet_rel_state.velocity_mag_name")
dr_group.add_variable("planet_rel_state.velocity_mag_direct")

def log_add_3vec(variable):
  for ii in range(3):
    dr_group.add_variable(variable + "[%d]" %ii)

log_add_3vec("planet_rel_state.relstate_name.state.trans.position")
log_add_3vec("planet_rel_state.relstate_name.state.trans.velocity")
log_add_3vec("planet_rel_state.relstate_direct.state.trans.position")
log_add_3vec("planet_rel_state.relstate_direct.state.trans.velocity")


trick.add_data_record_group(dr_group, trick.DR_Buffer)
