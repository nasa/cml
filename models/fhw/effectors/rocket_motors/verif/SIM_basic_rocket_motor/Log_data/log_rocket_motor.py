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

dr_group = trick.sim_services.DRAscii("test_data")
dr_group.set_cycle(1.0)
dr_group.freq = trick.sim_services.DR_Always

def log_add_3vec(var):
  for ii in range(3):
    dr_group.add_variable(var + "[%d]" %ii)

dr_group.add_variable("rocket_motor.motor_prop.dynamic_properties.consumable_mass")
dr_group.add_variable("rocket_motor.basic_motor.mass_flow_rate")
log_add_3vec("rocket_motor.basic_motor.position")
log_add_3vec("rocket_motor.basic_motor.thrust")
log_add_3vec("rocket_motor.basic_motor.thrust_unit_struc")
log_add_3vec("rocket_motor.basic_motor.moment")
log_add_3vec("rocket_motor.basic_motor.dispersions.motor_tolerance")
for ii in range(3) :
  for jj in range(3) :
    dr_group.add_variable("rocket_motor.basic_motor.T_struc_to_motor_frame[%d][%d]" %(ii, jj))

trick.add_data_record_group(dr_group, trick.DR_Buffer)
