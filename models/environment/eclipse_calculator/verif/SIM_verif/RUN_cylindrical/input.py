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

exec(open("RUN_conical/input.py").read())

# Change the shadow geometry from conical to cylindrical. The illumination
# fraction will immediately jump between 1 and 0 instead of changing gradually.
vehicle.eclipse.set_earth_shadow_geometry(trick.RadiationThirdBody.Cylindrical)
# Changing the Moon's shadow geometry has no effect but is included for code
# coverage.
vehicle.eclipse.set_moon_shadow_geometry(trick.RadiationThirdBody.Cylindrical)
