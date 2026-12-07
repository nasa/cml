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

# RUN_10_unassigned_frames_FAIL
# With this run, the setting of the target and originating frames is disabled
# When the pointing-ref-frame goes through activation, it will drop an error
# message and will not be made available.
# When the relative-derived-state tries to configure, it will not be able to
# find the pointing ref-frame, which will shut down the simulation.

print("\n\n***************************************************************")
print(" Target and originating frame pointers unset")
print("***************************************************************")

frame.set_frames = False
exec(open("RUN_01_Geometric/input.py").read())
trick.stop(0)
