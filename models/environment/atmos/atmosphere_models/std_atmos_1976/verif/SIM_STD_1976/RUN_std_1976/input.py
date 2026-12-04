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

#############  TRICK HEADER  ########################################
#
# PURPOSE:
#  (To define the input data for simulation RUN_entry_traj/ 
#
#####################################################################

#Auto-generated from the data file with this header:
#/*
# * Author : Brian Bihari
# * Date   : Oct 2014
# */


trick.sim_services.exec_set_trap_sigfpe(1)

#############  NUMERICAL DEFAULT DATA  #################
LOG_CYCLE = 1.0

#############  LOG DATA  #################
exec(open( "Log_data/log_std76_unit_rec.py").read())
log_std76_unit_rec( LOG_CYCLE )

#############  ASSIGNMENTS, CALLS, and CONTROL  #################

std76_unit.framework.data_file_name = "Unit_test/std1976.txt" 
std76_unit.framework.vars_file_name = "Unit_test/variables.txt" 


trick.sim_services.exec_set_terminate_time(1122)
