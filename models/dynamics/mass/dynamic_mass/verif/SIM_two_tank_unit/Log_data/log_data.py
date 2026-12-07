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

  dr_group.add_variable("mass_test.tank_a.core_properties.mass")
  dr_group.add_variable("mass_test.tank_b.core_properties.mass")
  dr_group.add_variable("mass_test.body.mass.composite_properties.mass")

  trick.add_data_record_group(dr_group, trick.DR_Buffer)


def log_countdown() :
  dr_group = trick.DRAscii("countdown_data")
  dr_group.thisown = 0
  dr_group.set_cycle(1.0)
  dr_group.freq = trick.sim_services.DR_Always

  dr_group.add_variable("mass_test.group.countdown_to_root_test")
  trick.add_data_record_group(dr_group, trick.DR_Buffer)
