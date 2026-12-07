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

# RUN_03_ephem_only_resubscribe runs similarly to RUN_01, with only the
# Ephem-based pointing frame and accompanying relative-state.
# Like FAIL_noephem_with_subscriptions, the frame is deactivated at sim-start and re-activated some time
# later.  Unlike FAIL_noephem_with_subscriptions, the re-activation is successful.

# NOTE - FOR THIS SIM, the model must be subscribed at initialization.  This is
#        only because the pointing frame is required when this S_define
#        initializes the relative state.
#        Initial subscription to the frame is not a requirement for the
#        pointing-frame model per se; without the relative-state, or with a
#        delayed initialization of the relative state, it would not be
#        necessary to subscribe the model until it is actually needed.
exec(open("common_input.py").read())
test.ephem_rotating_frame.subscribe()
trick.add_read(0, 'test.ephem_rotating_frame.unsubscribe()')
trick.add_read(300000, 'test.ephem_rotating_frame.subscribe()')
