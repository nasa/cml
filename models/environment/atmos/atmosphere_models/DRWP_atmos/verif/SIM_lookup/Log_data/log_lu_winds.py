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

drg = trick.DRAscii("lu_winds")
drg.freq = trick.DR_Always
drg.set_cycle(1)
trick.add_data_record_group(drg, trick.DR_Buffer)

# these two will not equal if there is an altitude bias
drg.add_variable("luwinds.altitude")
drg.add_variable("luwinds.lookup_table_winds.altitude")

drg.add_variable("luwinds.lookup_table_winds.u")
drg.add_variable("luwinds.lookup_table_winds.v")
drg.add_variable("luwinds.lookup_table_winds.w")
drg.add_variable("luwinds.lookup_table_winds.rho")
drg.add_variable("luwinds.lookup_table_winds.P")
drg.add_variable("luwinds.lookup_table_winds.T")
drg.add_variable("luwinds.lookup_table_winds.wind_number")
drg.add_variable("luwinds.lookup_table_winds.SOS")
for ii in range(3):
    drg.add_variable("luwinds.lookup_table_winds.wind_velocity_tc[{0}]".format(ii))
drg.add_variable("luwinds.lookup_table_winds.wind_angle_blowing_from")
drg.add_variable("luwinds.lookup_table_winds.wind_vmag")

