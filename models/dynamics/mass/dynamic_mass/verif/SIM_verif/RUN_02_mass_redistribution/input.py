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

# This run tests the effect of the delta_mass_is_redistributed flag.
# With this flag, the composite-body state should not be affected
# by mass changes because it is assumed that all mass changes are redistributions,
# i.e. the mass remains in the vehicle.
exec(open("RUN_01_nominal/input.py").read())
vehicle.group.delta_mass_is_redistributed = True
