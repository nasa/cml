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

def log_3vec( drg, var):
  for ii in range(3) :
    drg.add_variable(var + "[%d]" %ii)
def log_3x3( drg, var):
  for ii in range(3) :
    log_3vec( drg, var + "[%d]" %ii)

dr_group = trick.DRAscii("test_data")
dr_group.set_cycle(1.0)
dr_group.freq = trick.DR_Always
trick.add_data_record_group(dr_group, trick.DR_Buffer)

log_3vec( dr_group, "verif.corr_state.pos_error")
log_3vec( dr_group, "verif.dispersed_position")
log_3vec( dr_group, "verif.corr_state.vel_error")
log_3vec( dr_group, "verif.dispersed_velocity")


def log_att():
  log_3vec( dr_group, "verif.corr_state.att_error")
  log_3x3( dr_group, "verif.dispersed_T_mx")

def log_prm():
  for ii in range(5) :
    dr_group.add_variable("verif.corr_state.prm_error[%d]" %ii)

def log_sensor_error():
  log_3vec( dr_group, "verif.corr_state.sensor_error_state_error")
  log_3vec( dr_group, "verif.dispersed_sensor_error_state")
