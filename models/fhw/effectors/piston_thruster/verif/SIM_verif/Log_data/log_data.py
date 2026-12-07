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
  recording_group_name =  "test_data"
  dr_group = trick.DRAscii(recording_group_name)
  dr_group.thisown = 0
  dr_group.set_cycle(log_cycle)
  dr_group.freq = trick.DR_Always

  def log_3vec( variable ) :
    for ii in range(3) :
      dr_group.add_variable("%s[%d]" %(variable, ii))

  dr_group.add_variable("pistons_unit_test.time" )
  dr_group.add_variable("pistons_unit_test.pistons.param.mode" )

  log_3vec("pistons_unit_test.pistons.out_A.force")
  log_3vec("pistons_unit_test.pistons.out_A.moment")
  log_3vec("pistons_unit_test.pistons.out_B.force")
  log_3vec("pistons_unit_test.pistons.out_B.moment")

  log_3vec("pistons_unit_test.pistons.thrusterA.sideA.out.force")
  log_3vec("pistons_unit_test.pistons.thrusterA.sideA.out.moment")
  log_3vec("pistons_unit_test.pistons.thrusterA.sideB.out.force")
  log_3vec("pistons_unit_test.pistons.thrusterA.sideB.out.moment")

  log_3vec("pistons_unit_test.pistons.thrusterB.sideA.out.force")
  log_3vec("pistons_unit_test.pistons.thrusterB.sideA.out.moment")
  log_3vec("pistons_unit_test.pistons.thrusterB.sideB.out.force")
  log_3vec("pistons_unit_test.pistons.thrusterB.sideB.out.moment")

  log_3vec("pistons_unit_test.pistons.thrusterC.sideA.out.force")
  log_3vec("pistons_unit_test.pistons.thrusterC.sideA.out.moment")
  log_3vec("pistons_unit_test.pistons.thrusterC.sideB.out.force")
  log_3vec("pistons_unit_test.pistons.thrusterC.sideB.out.moment")

  trick.add_data_record_group(dr_group, trick.DR_Buffer)

  return
