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

#Uses the ExampleTableSet1 table which uses mach, alpha, beta as the independent variables
# and populates CA, CY, CN, Cl_mrc, Cm_mrc, Cn_mrc as did RUN_01d_AYN
exec(open( "input_common.py").read())
exec(open( "Log_data/log_data.py").read())
drg2.add_variable("aero.interface.executive.coefficients.CA")
drg2.add_variable("aero.interface.executive.coefficients.CY")
drg2.add_variable("aero.interface.executive.coefficients.CN")
drg2.add_variable("aero.interface.executive.coefficients.Cl_mrc")
drg2.add_variable("aero.interface.executive.coefficients.Cm_mrc")
drg2.add_variable("aero.interface.executive.coefficients.Cn_mrc")

aero.interface.executive.change_table(aero.example_table)
trick.stop(8)
