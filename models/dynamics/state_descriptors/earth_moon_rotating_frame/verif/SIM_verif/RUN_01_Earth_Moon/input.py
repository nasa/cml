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

# RUN_01 through RUN_06 test a static vehicle while the Earth-Moon complete
# a complete rotation.
# The unit-test-data provide the state of Moon and Earth; these values were
# generated in advance from a simple sim that simply logged the planet states
# at intervals of 100,000 s
exec(open("Modified_data/env_setup.py").read())
exec(open("Log_data/log_data.py").read())

test.em_rotating_frame.subscribe()
test.em_rotating_frame.set_orientation(trick.cml.EarthMoonRotatingFrame.Earth_Moon)
vehicle.rel_state.target_frame_name = "Earth.em_rot"

test.framework.data_file_name = "Unit_test_data/ephem_data.txt"
test.framework.vars_file_name = "Unit_test_data/ephem_variables.txt"

trick.stop(26)
