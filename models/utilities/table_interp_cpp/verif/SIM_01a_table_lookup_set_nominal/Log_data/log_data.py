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

dr_group = trick.DRAscii("test_data")
dr_group.set_cycle(1.0)
dr_group.freq = trick.DR_Always
trick.add_data_record_group(dr_group, trick.DR_Buffer)

dr_group.add_variable("testing_model.independent_vars[0]")
dr_group.add_variable("testing_model.test_so_defined.indep0_ix")
dr_group.add_variable("testing_model.test_so_defined.indep0.fraction")
dr_group.add_variable("testing_model.test_so_defined.indep0_off_table")
dr_group.add_variable("testing_model.test_so_defined.indep0.prox_override")
dr_group.add_variable("testing_model.test_so_defined.indep0.index_prox")

for i in range(1, 4) : # [1, 2, 3]
   dr_group.add_variable("testing_model.independent_vars[%d]" %i)
   dr_group.add_variable("testing_model.test_so_defined.indep%d_ix" %i)
   dr_group.add_variable("testing_model.test_so_defined.indep%d.fraction" %i)

for i in range(3) :
   dr_group.add_variable("testing_model.test_so_defined.dependent_vars[%d]" %i)
for i in range(3) :
   dr_group.add_variable("testing_model.test_on_the_fly.dependent_vars[%d]" %i)
