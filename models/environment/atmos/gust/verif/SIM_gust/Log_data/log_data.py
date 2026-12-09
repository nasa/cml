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

dr_group = trick.DRAscii("verif")
dr_group.set_cycle(0.5)
dr_group.freq = trick.DR_Always
trick.add_data_record_group(dr_group, trick.DR_Buffer)

dr_group.add_variable(   "gust_unit.gust.magnitude")
for ii in range(3) :
  dr_group.add_variable("gust_unit.gust.gust_vector[%d]"%ii)

#def
#dr_group.add_variable(   "gust_unit.time")
#dr_group.add_variable(   "gust_unit.gust.maximum_magnitude")
#dr_group.add_variable(   "gust_unit.gust.period")
#dr_group.add_variable(   "gust_unit.gust.phase_angle")
#for ii in range(0,3) :
#  dr_group.add_variable("gust_unit.gust.direction[%d]" %ii)
