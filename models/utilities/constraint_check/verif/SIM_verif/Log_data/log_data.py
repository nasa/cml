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

def log_constraint(var, n):
  drg = trick.DRAscii(var)
  drg.thisown = False
  drg.set_cycle(0.1)
  drg.freq = trick.DR_Always
  trick.add_data_record_group(drg, trick.DR_Buffer)
  drg.add_variable("test.var_i")
  drg.add_variable("test.constraints."+var+".violation_count")
  drg.add_variable("test.constraints."+var+".violated")
  for ii in range(n):
    drg.add_variable("test.constraints."+var+".tests[%d].violation" %ii)

def log_constraint_t(var, n):
  drg = trick.DRAscii(var)
  drg.thisown = False
  drg.set_cycle(0.1)
  drg.freq = trick.DR_Always
  trick.add_data_record_group(drg, trick.DR_Buffer)
  drg.add_variable("test.var_i")
  drg.add_variable("test.constraints."+var+".violation_count")
  drg.add_variable("test.constraints."+var+".violated")
  for ii in range(n):
    drg.add_variable("test.constraints."+var+".tests[%d].violation" %ii)
  for ii in range(n):
    drg.add_variable("test.constraints."+var+".tests[%d].violation_timer" %ii)
  drg.add_variable("test.constraints."+var+".test_violated_time_limit")
  drg.add_variable("test.constraints."+var+".test_violated_index")


