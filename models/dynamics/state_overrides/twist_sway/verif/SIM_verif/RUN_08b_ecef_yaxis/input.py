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

# Position reference point on ECEF -y-axis.  Transformations should be:
#   ENU       ECEF
#   East       +x
#   North      +z
#   Up         -y
import math
exec(open("RUN_00_baseline/input.py").read())
log_add_ecef()
ts_so.evaluate_ecef = True
inv_sqrt2 = 1.0 / math.sqrt(2)
ts_so.ts.Q_enu_to_ecef.scalar = inv_sqrt2
ts_so.ts.Q_enu_to_ecef.vector = [inv_sqrt2, 0.0, 0.0]

dr_group.add_variable("ts_so.ts_y_in_ecef[1]")
dr_group.add_variable("ts_so.ts_y_in_ecef[0]")
dr_group.add_variable("ts_so.ts_x_in_ecef[1]")

trick.stop(30)
