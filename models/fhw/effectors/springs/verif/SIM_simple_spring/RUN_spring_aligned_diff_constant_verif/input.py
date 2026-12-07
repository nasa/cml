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

exec(open("Log_data/log_spring_verif_rec.py").read())
log_test_data(0.01)

exec(open("Modified_data/env_setup.py").read())
exec(open("Modified_data/springs_aligned_diff_spring_constants.py").read())

trick.add_read(1,"""
veh_action.detach.active = True
""")

trick.sim_services.exec_set_terminate_time(2)
