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

def log_test_data ( log_cycle ) :
  dr_group = trick.DRAscii("test_data")
  dr_group.thisown = 0
  dr_group.set_cycle(log_cycle)
  dr_group.freq = trick.DR_Always

  dr_group.add_variable("vehicle.grav_controls_earth.gradient")
  dr_group.add_variable("vehicle.body.grav_interaction.grav_pot")
  for ii in range(0,3) :
    dr_group.add_variable("vehicle.body.composite_body.state.trans.position[" + str(ii) + "]" )
    dr_group.add_variable("vehicle.body.composite_body.state.trans.velocity[" + str(ii) + "]" )
    dr_group.add_variable("vehicle.body.grav_interaction.grav_accel[" + str(ii) + "]" )

  trick.add_data_record_group(dr_group, trick.DR_Buffer)

  return

def log_fast_grav( log_cycle) :
  dr_group = trick.DRAscii("fast_grav_data")
  dr_group.thisown = 0
  dr_group.set_cycle(log_cycle)
  dr_group.freq = trick.DR_Always
  dr_group.add_variable("vehicle.grav_controls_earth.count_limit")
  dr_group.add_variable("vehicle.grav_controls_earth.threshold_ratio_delta_acc")
  dr_group.add_variable("vehicle.grav_controls_earth.count")
  trick.add_data_record_group(dr_group, trick.DR_Buffer)
  return

