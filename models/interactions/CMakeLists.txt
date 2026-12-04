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
        interactions

    HEADERS
        aero/include/aero_coefficients.hh
        aero/include/aero_environment.hh
        aero/include/aero_executive_base.hh
        aero/include/aero_executive_simple.hh
        aero/include/aero_executive_simple_lift_drag.hh
        aero/include/aero_executive_table.hh
        aero/include/aero_interface_base.hh
        aero/include/aero_interface_base_extended.hh
        aero/include/aero_interface_output.hh
        aero/include/aero_interface_simple.hh
        aero/include/aero_interface_simple_lift_drag.hh
        aero/include/aero_interface_table.hh
        aero/include/aero_table_set.hh
        aero/include/aero_table_set_base.hh
        subsonic_wake/include/subsonic_wake.hh
        subsonic_wake/include/wake_bodies.hh
        subsonic_wake/include/wake_effects.hh
        subsonic_wake/include/wake_params.hh

    SOURCES
        aero/src/aero_executive_simple.cc
        aero/src/aero_executive_simple_lift_drag.cc
        aero/src/aero_executive_table.cc
        aero/src/aero_executive_table_disperse.cc
        aero/src/aero_interface_base.cc
        aero/src/aero_interface_simple.cc
        aero/src/aero_interface_simple_lift_drag.cc
        aero/src/aero_interface_table.cc
        aero/src/aero_table_set_base.cc
        subsonic_wake/src/prf_model.cc
        subsonic_wake/src/reverse_flow.cc
        subsonic_wake/src/subsonic_wake.cc
        subsonic_wake/src/wake_bodies.cc
        subsonic_wake/src/wake_effects_base.cc
)
