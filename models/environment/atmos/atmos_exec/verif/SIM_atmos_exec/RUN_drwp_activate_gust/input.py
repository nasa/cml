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

exec(open("RUN_drwp/input.py").read())

# Turn on Gust for veh1 and configure it with some data

veh1.atmos_exec.gust.gust_frame      = trick.cml.GustModel.TD_FRAME  # Default frame
veh1.atmos_exec.gust.direction = [1.0, 0.0, 0.0]       # x-dir
veh1.atmos_exec.gust.maximum_magnitude = 200.0         # Strength of gust
veh1.atmos_exec.gust.period   = 50.0                   # Gust for 50 sec

# Start gust at 50 sec in
trick.add_read(50, "veh1.atmos_exec.gust.start = True")

trick.stop(200.0)
