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

import trick

def log_properties(drg, prop_set):
  drg.add_variable( prop_set+".mass")
  for ii in range(3):
    drg.add_variable( prop_set+".position[%d]" %ii)
  for ii in range(3):
    for jj in range(3):
      drg.add_variable( prop_set+".inertia[%d][%d]" %(ii,jj))

def log_body(drg, body):
  log_properties( drg, body+".composite_properties")
  log_properties( drg, body+".core_properties")



def log_default():
  dr_group = trick.DRAscii("test_data")
  dr_group.thisown = 0
  dr_group.set_cycle(1.0)
  dr_group.freq = trick.DR_Always
  trick.add_data_record_group(dr_group, trick.DR_Buffer)

  for ib in range(3):
    log_body( dr_group, "so.body[%d]" %ib)
