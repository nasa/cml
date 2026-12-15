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

exec(open("common_input.py").read())
common_input(1.0)

# Use OrbitalElements for position to set use_trans_init False
# to elicit a warning
# Also sets use_orb_init to True to test that branch
test.state_init.position_input_data_type = trick.cml.StateInitialize.OrbitalElements
test.state_init.orb_elem_init.set = trick.DynBodyInitOrbit.SmaEccIncAscnodeArgperTimeperi
test.state_init.orb_elem_init.semi_major_axis = 6600000
test.state_init.orb_elem_init.eccentricity    = 0.001
test.state_init.orb_elem_init.inclination     = 0.0
test.state_init.orb_elem_init.ascending_node  = 0.0
test.state_init.orb_elem_init.arg_periapsis   = 0.0
test.state_init.orb_elem_init.time_periapsis  = 0.0
test.state_init.velocity_input_data_type = trick.cml.StateInitialize.Off
