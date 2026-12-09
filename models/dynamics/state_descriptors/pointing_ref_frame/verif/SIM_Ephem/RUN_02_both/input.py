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

# RUN_02_both runs the Ephem-based pointing frame and accompanying
# relative-state AND the simpler pointing-frame with no Ephemerides connections.
# Because the ephemerides tree is established by the activation of the
# ephem-rotating-frame, the non-ephem-rotating-frame instance will work because
# it uses the same frames.
# But see the effect of this hidden dependency in FAIL_noephem_only
# when the ephem-rotating-frame is removed.
exec(open("common_input.py").read())
test.use_non_ephem = True
test.ephem_rotating_frame.subscribe()
test.non_ephem_rotating_frame.subscribe()
