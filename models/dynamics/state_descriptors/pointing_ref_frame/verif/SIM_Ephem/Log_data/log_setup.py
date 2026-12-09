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

# Setup for data logging for pointing reference frame output
def add_3vec( drg, var):
  for ii in range(3) :
    drg.add_variable(var +"[" + str(ii) + "]" )
def add_3x3( drg, var):
  for jj in range(3):
    add_3vec( drg, var + "[" + str(jj) + "]")

dr_group = trick.sim_services.DRAscii("test_data")
dr_group.set_cycle(40000)
dr_group.freq = trick.sim_services.DR_Always
trick.add_data_record_group(dr_group, trick.DR_Buffer)

add_3vec( dr_group,"earth.planet.inertial.state.trans.position")
add_3vec( dr_group,"sun.planet.inertial.state.trans.position")
add_3vec( dr_group,"test.ephem_rel_state.rel_state.trans.position")
add_3vec( dr_group,"test.ephem_rel_state.rel_state.trans.velocity")
dr_group.add_variable( "test.ephem_rotating_frame.pointing_frame.state.rot.ang_vel_this[2]")
add_3vec( dr_group,"test.non_ephem_rel_state.rel_state.trans.position")
add_3vec( dr_group,"test.non_ephem_rel_state.rel_state.trans.velocity")
dr_group.add_variable( "test.non_ephem_rotating_frame.pointing_frame.state.rot.ang_vel_this[2]")
