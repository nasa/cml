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

drg = trick.DRAscii("test_data")
drg.set_cycle(1.0)
drg.freq = trick.DR_Always
trick.add_data_record_group(drg, trick.DR_Buffer)

def log_3vec( drg_, var):
  for ii in range(3):
    drg_.add_variable(var + "[%d]" %ii)

def log_3x3( drg_, var):
  for ii in range(3):
    log_3vec(drg_, var + "[%d]" %ii)

log_3vec( drg, "vehicle.body.composite_body.state.trans.position")
log_3vec( drg, "vehicle.body.composite_body.state.trans.velocity")
log_3x3(  drg, "vehicle.body.composite_body.state.rot.T_parent_this")
log_3vec( drg, "vehicle.body.composite_body.state.rot.ang_vel_this")
log_3vec( drg, "vehicle.body.composite_body.state.rot.Q_parent_this.vector")
drg.add_variable("vehicle.body.composite_body.state.rot.Q_parent_this.scalar")
