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

# RUNs for this sim track the earth and sun positions.
# A vehicle is initialized on the earth-sun vector, and maintains the same
# earth-inertial state throughout.
# The pointing-frame is earth-to-sun.

# FAIL_noephem_only runs only the simpler pointing-frame with no
# Ephemerides connections.
# Because the simple implementation is not able to add the
# target/originating frame to the ephemeris tree, this will fail.
exec(open("common_input.py").read())
test.use_non_ephem = True
test.use_ephem = False
test.non_ephem_rotating_frame.subscribe()

print("*********************************************************")
print("Terminal error.  Ephem tree has not been built.")
print("Sun.inertial and Earth.inertial are not the same tree")
print("*********************************************************")
