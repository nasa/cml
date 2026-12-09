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
trick.add_data_record_group(dr_group, trick.DR_Buffer)


dr_group.add_variable("test.f")
dr_group.add_variable("test.d")
dr_group.add_variable("test.i")
dr_group.add_variable("test.ui")
dr_group.add_variable("test.l")
dr_group.add_variable("test.ul")
dr_group.add_variable("test.ll")
dr_group.add_variable("test.ull")
dr_group.add_variable("test.s")
dr_group.add_variable("test.bt1")
dr_group.add_variable("test.bt2")
dr_group.add_variable("test.bt3")
dr_group.add_variable("test.bf1")
dr_group.add_variable("test.bf2")
dr_group.add_variable("test.bf3")
