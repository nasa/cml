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

exec(open("Log_data/log_verif.py").read())
log_verif(1.0)

exec(open("Modified_data/env_setup.py").read())

# Body is created at construction, don't need trick.add_read() like with integ groups
dummy_veh_launcher_verif.launcher.set_intended_integ_body(None)
dummy_veh_launcher_verif.launcher.set_intended_integ_group(None)

trick.add_read(10, """
dummy_veh_launcher_verif.launcher.launch()
""")

trick.add_read(50, """
dummy_veh_launcher_verif.launcher.initialize_integ_group_actions()
""")
trick.sim_services.exec_set_terminate_time(100.0)
