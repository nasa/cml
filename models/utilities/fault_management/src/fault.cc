// Copyright 2026 National Aeronautics and Space Administration
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

/*############################################################################
PURPOSE:
  (Base class for managing fault injection for a single variable.)

LIBRARY DEPENDENCIES:
  ((cml/models/utilities/cml_message/src/cml_message.cc))

PROGRAMMERS:
  (((Andrew Spencer)  (OSR) (June 2015) (CR3333) (Initial version))
   ((Daniel Ghan) (OSR) (October 2021) (Antares) (Refactor for V&V)))
############################################################################*/

#include "../include/fault.hh"
#include "../include/trigger_group.hh"
#include "cml/models/utilities/cml_message/include/cml_message.hh"
#include <string>

namespace cml {

/*******************************************************************************
initialize
Purpose:(Initializes the fault. This method only sets the initialized flag, but
         some child classes perform checks first.)
*******************************************************************************/
void Fault::initialize() {
  initialized = true;
}


/*******************************************************************************
update
Purpose:(Injects the fault if a trigger group has been triggered.)
*******************************************************************************/
void Fault::update() {
  if (initialized && enabled && is_triggered()) {
    if (is_fire_limited) {
      if (fire_count >= fire_limit) {
        // Set enabled = false and overwrite the was_triggered_last_pass flag
        // so that if the fault is re-enabled, it will launch as though from
        // a fresh triggering; it can then fire another <fire_limit> times.
        disable();
        return;
      }
      fire_count++;
    }

    overwrite_value();
  }
}


/*******************************************************************************
add_trigger_group
Purpose:(Adds a trigger group to the fault.)
*******************************************************************************/
void Fault::add_trigger_group(TriggerGroup& trigger_group) {
  trigger_groups.push_back(&trigger_group);
}


/*******************************************************************************
set_param
Purpose:(Generic method for setting fault parameters. This base method is
         called if the child class does not recognize the parameter name.)
*******************************************************************************/
bool Fault::set_param( const std::string& param_name,
                       [[maybe_unused]] double value,
                       [[maybe_unused]] bool reset_nominal)
{
  message::error(__FILE__, __LINE__,
    "Fault Management Error\n",
    "The fault: ", name, "\nwas asked to set the unknown parameter: ", param_name, "\n");
  return false;
}


/*******************************************************************************
is_triggered
Purpose:(Determines whether any trigger group is triggered.)
*******************************************************************************/
bool Fault::is_triggered() {
  bool is_triggered = false;
  for (auto* tg : trigger_groups) {
    // Operate on all trigger groups (even if it has already been determined
    // that one of them is triggered) because periodic triggers should be
    // updated every frame.
    if (tg->operate()) {
      // cppcheck-suppress useStlAlgorithm
      is_triggered = true;
    }
  }

  // If this is a fresh trigger, then reset anything that needs to be reset
  // for a new application of the fault.
  if (!was_triggered_last_pass && is_triggered) {
    reset();
  }

  was_triggered_last_pass = is_triggered;

  return is_triggered;
}

} // namespace cml
