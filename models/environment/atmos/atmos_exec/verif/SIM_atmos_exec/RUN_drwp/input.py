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

exec(open("RUN_no_atmos/input.py").read())

earth.DRWP_atmos.drwpFileName = "Binaries/DRWP_no_w_comp.bin"

veh1.atmos_exec.atmos_model = trick.cml.AtmosphereExec.ATMOS_DRWP
veh2.atmos_exec.atmos_model = trick.cml.AtmosphereExec.ATMOS_DRWP
veh1.atmos_exec.winds_model = trick.cml.AtmosphereExec.WINDS_DRWP
veh2.atmos_exec.winds_model = trick.cml.AtmosphereExec.WINDS_DRWP
