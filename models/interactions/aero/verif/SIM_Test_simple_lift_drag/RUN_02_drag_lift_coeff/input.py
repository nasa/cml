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

exec(open("input_common.py").read())
exec(open("Log_data/log_data.py").read())
aero.interface.executive.Aref = 2.0
aero.interface.executive.CD = 0.4
aero.interface.executive.CL = 0.2
aero.interface.executive.set_aero_type(trick.cml.AeroExecutiveSimpleLiftDrag.lift_drag_coeff)
