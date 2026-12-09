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

# Purpose: "nominal" scenario

exec(open("Log_data/log_verif.py").read())
log_group1_verif(1.0)
log_group2_verif(1.0)

trick_logging_verif.input1.data_file_name = "unit_test/data.txt"
trick_logging_verif.input1.vars_file_name = "unit_test/vars.txt"

trick.sim_services.exec_set_terminate_time(6.0)
