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

include(AddCMLLibrary)
add_cml_library(
    NAME
        fhw
    HEADERS
        effectors/piston_thruster/include/piston_thruster.hh
        effectors/piston_thruster/include/piston_thruster_group.hh
        effectors/rcs_generic/include/Example_RcsAdvanced.hh
        effectors/rcs_generic/include/rcs_build_trail.hh
        effectors/rcs_generic/include/rcs_generic.hh
        effectors/rcs_generic/include/rcs_group.hh
        effectors/rcs_generic/include/rcs_jet.hh
        effectors/rcs_generic/include/rcs_prop_pod.hh
        effectors/rcs_generic/include/rcs_scale_factor_interface.hh
        effectors/rocket_motors/include/rocket_motor_basic.hh
        effectors/rocket_motors/include/rocket_motor_dispersions.hh
        effectors/rocket_motors/include/rocket_motor_multi_nozzle.hh
        effectors/rocket_motors/include/rocket_motor_nozzle.hh
        effectors/rocket_motors/include/rocket_motor_table_thrust.hh
        effectors/springs/include/mass_body_detach_with_springs.hh
        effectors/springs/include/simple_spring_group.hh
        effectors/springs/include/simple_spring_individual.hh
        effectors/two_level_vent/include/two_level_vent.hh
        effectors/two_level_vent/include/two_level_vent_set.hh
        effectors/vent/include/simple_vent.hh
        effectors/vent/include/vent.hh
        effectors/vent/include/vent_set.hh

    SOURCES
        effectors/piston_thruster/src/piston_thruster.cc
        effectors/piston_thruster/src/piston_thruster_group.cc
        effectors/rcs_generic/src/rcs_build_trail.cc
        effectors/rcs_generic/src/rcs_generic.cc
        effectors/rcs_generic/src/rcs_group.cc
        effectors/rcs_generic/src/rcs_jet.cc
        effectors/rcs_generic/src/rcs_prop_pod.cc
        effectors/rocket_motors/src/rocket_motor_basic.cc
        effectors/rocket_motors/src/rocket_motor_dispersions.cc
        effectors/rocket_motors/src/rocket_motor_multi_nozzle.cc
        effectors/rocket_motors/src/rocket_motor_nozzle.cc
        effectors/rocket_motors/src/rocket_motor_table_thrust.cc
        effectors/springs/src/simple_spring_group.cc
        effectors/springs/src/simple_spring_individual.cc
        effectors/two_level_vent/src/two_level_vent.cc
        effectors/two_level_vent/src/two_level_vent_set.cc
        effectors/vent/src/simple_vent.cc
        effectors/vent/src/vent.cc
        effectors/vent/src/vent_set.cc
)
