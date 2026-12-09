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
        vehicle_management

    HEADERS
        commandable_action/include/commandable_action.hh
        commandable_action/include/commandable_action_set.hh
        compound_events/include/compound_event.hh
        compound_events/include/compound_event_manager.hh
        compound_events/include/compound_event_python_interface.hh
        compound_events/include/event_trigger.hh
        compound_events/include/event_trigger_set.hh
        dummy_vehicle_launcher/include/dummy_vehicle_launcher.hh
        events_manager/include/event_action.hh
        events_manager/include/event_action_base.hh
        events_manager/include/event_variable_assignment.hh
        events_manager/include/vehicle_events_manager.hh
        events_manager/include/watch_values_base.hh
        events_manager/include/watch_values_base_core.hh
        events_manager/include/watch_values_base_multi.hh
        events_manager/include/watch_values_delay.hh
        events_manager/include/watch_values_flipflop.hh
        events_manager/include/watch_values_set.hh
        events_manager/include/watch_values_specific.hh
        events_manager/include/watch_values_specific__jeod.hh

    SOURCES
        commandable_action/src/commandable_action.cc
        commandable_action/src/commandable_action_set.cc
        compound_events/src/compound_event.cc
        compound_events/src/compound_event_manager.cc
        compound_events/src/compound_event_python_interface.cc
        compound_events/src/event_trigger.cc
        compound_events/src/event_trigger_set.cc
        dummy_vehicle_launcher/src/dummy_vehicle_launcher.cc
        events_manager/src/vehicle_events_manager.cc
        events_manager/src/watch_values_base_core.cc
        events_manager/src/watch_values_flipflop.cc
        events_manager/src/watch_values_set.cc
)
