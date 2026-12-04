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

exec(open("RUN_01_baseline/input.py").read())
log_basic_addon()

vehicle.nozzle_position = [1.8, 0 ,0]
vehicle.mass_consumption = 0.4
# Alternative value; uncomment this line for more rotations.
#vehicle.mass_consumption = 0.1
trick.stop(25.0)
