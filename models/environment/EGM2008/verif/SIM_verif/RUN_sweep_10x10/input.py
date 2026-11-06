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

# This test case produces a sweep of the entire globe in 10 degree increments.
# A similar test case is run in the MSL model, then the MSL altitudes can be
# compared against the output of this model to ascertain how closely the two
# models match.
# Note that the msl-altitude is the definition of the altitude of the ellipsoid
# above MSL, while this model provides the altitude of the geoid
# above the ellipsoid, so they are arithmetic inverses.

exec( open("Log_data/log_data.py").read())
test.egm.subscribe()
test.lat_lon_sweep(10,10)
trick.stop(19*37)
