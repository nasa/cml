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

# PURPOSE:
#    (Log RCS generic test data.)
#
# PROGRAMMERS:   
#    (((Edward McCants) (CSDL) (Oct 2014) (ANTARES)))

dr_group = trick.DRAscii("rcs_generic")
dr_group.thisown = 0
dr_group.set_cycle(0.025)
dr_group.freq = trick.DR_Always

for ii in range(0,3) :
  dr_group.add_variable("test.rcs.force[%d]" %ii)
  dr_group.add_variable("test.rcs.torque[%d]" %ii)

  for jj in range(1,4) :
    dr_group.add_variable("test.rcs.jet_0%d.force[%d]" %(jj, ii))
    dr_group.add_variable("test.rcs.jet_0%d.torque[%d]" %(jj, ii))

dr_group.add_variable("test.rcs.rcs_pod_1.sum_consumption")
dr_group.add_variable("test.rcs.rcs_pod_2.sum_consumption")


trick.add_data_record_group(dr_group, trick.DR_Buffer)
