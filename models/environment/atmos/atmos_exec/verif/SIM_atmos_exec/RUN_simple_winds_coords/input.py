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

exec(open("RUN_simple_winds_components/input.py").read())
veh1.atmos_exec.winds_simple.set_altitude_type(trick.cml.AtmosphereExec_SimpleLookupWind.Topocentric)
veh1.atmos_exec.winds_simple.wind_components_type = trick.cml.AtmosphereExec_SimpleLookupWind.Topocentric
veh2.atmos_exec.winds_simple.set_altitude_type(trick.cml.AtmosphereExec_SimpleLookupWind.Spherical)
trick.add_read(500.0, """
veh1.atmos_exec.winds_simple.set_altitude_type(trick.cml.AtmosphereExec_SimpleLookupWind.Topodetic)
veh1.atmos_exec.winds_simple.wind_components_type = trick.cml.AtmosphereExec_SimpleLookupWind.Topodetic
veh2.atmos_exec.winds_simple.set_altitude_type(trick.cml.AtmosphereExec_SimpleLookupWind.Topocentric)
veh2.atmos_exec.winds_simple.wind_components_type = trick.cml.AtmosphereExec_SimpleLookupWind.Topocentric
""")
