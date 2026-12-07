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

#This unit test is to increase code coverage for the model.
#Specifically to hit line 90. 

exec(open("Log_data/log_data.py").read())
log_test_data(1.0)

vehicle.detach_B_from_A.apply(dynamics.dyn_manager)
trick.sim_services.exec_set_terminate_time(10)
