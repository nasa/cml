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

exec(open("common_input.py").read())
log_test_data(10.0)
test.prop_time = 0.0

trick.sim_services.exec_set_terminate_time(6010)

test.grav_controls_earth.degree = 8
test.grav_controls_earth.order = 8
test.grav_controls_sun.active = False
test.grav_controls_moon.active = False
