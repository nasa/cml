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

# This tests the error handling for the case where the EarthMoonRotatingFrame::set_orientation(...)
# gets called after the rotating frame has been initialized.
exec(open("RUN_01_Earth_Moon/input.py").read())
trick.add_read(1, "test.em_rotating_frame.set_orientation(test.em_rotating_frame.Moon__Earth_to_Moon)")
vehicle.rel_state.target_frame_name = "Earth.em_rot"
