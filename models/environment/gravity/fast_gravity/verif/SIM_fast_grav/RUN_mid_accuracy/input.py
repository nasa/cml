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

exec(open("Log_data/log_data.py").read())
log_test_data(100)
log_fast_grav(100)

exec(open("Modified_data/env_setup.py").read())

vehicle.grav_controls_earth.degree = 16
vehicle.grav_controls_earth.order = 16

exec(open("Modified_data/fast_grav_setup.py").read())

vehicle.grav_controls_earth.threshold_ratio_delta_acc = 1.0E-6
vehicle.grav_controls_earth.reset_count_limit();

trick.sim_services.exec_set_terminate_time(16200)
