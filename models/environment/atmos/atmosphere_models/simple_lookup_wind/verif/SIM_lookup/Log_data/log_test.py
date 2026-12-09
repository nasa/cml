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

drg.add_variable("test.altitude")
drg.add_variable("test.wind.wind_blowing_from")
drg.add_variable("test.wind.wind_vertical_up")
drg.add_variable("test.wind.wind_magnitude_horizontal")
drg.add_variable("test.wind.wind_magnitude")
for ii in range(3):
  drg.add_variable("test.wind.wind_component[" + str(ii) + "]")

trick.add_data_record_group(drg, trick.DR_Buffer)
