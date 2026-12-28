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
  (Handling for groups of triggers)

PROGRAMMERS:
  (((Andrew Spencer)  (OSR) (June 2015) (CR3333) (Initial version))
   ((Daniel Ghan) (OSR) (October 2021) (Antares) (Refactor for V&V)))
############################################################################*/

#include "../include/trigger_group.hh"
#include <string>
#include <utility>

namespace cml {

/*******************************************************************************
operate
Purpose:(Determines whether all of the triggers are triggered.)
*******************************************************************************/
bool TriggerGroup::operate() {

  bool triggered = true;
  bool are_any_triggers_active = false;

  for (auto& it : triggers) {
    if (it.first) {
      triggered = it.second->operate() && triggered;
      are_any_triggers_active = true;
      // Operate on all active triggers (even if it has already been
      // determined that one of them is not triggered) because periodic
      // triggers should be updated every frame.
    }
  }

  return triggered && are_any_triggers_active;

}


/*******************************************************************************
add_trigger
Purpose:(Adds a trigger to the group.)
*******************************************************************************/
void TriggerGroup::add_trigger( TriggerBase& trigger) {
  triggers.emplace_back(true, &trigger);
}


/*******************************************************************************
set_trigger_enable
Purpose:(Enables or disables a trigger in this group. If there are multiple
         triggers with the same name, they will be enabled/disabled together.)
*******************************************************************************/
bool TriggerGroup::set_trigger_enable( const std::string & trigger_name,
                                       bool                enable_flag)
{
  bool trigger_found = false;
  for (auto& [trigger_enabled, trigger] : triggers) {
    if (trigger_name == trigger->name) {
      trigger_enabled = enable_flag;
      trigger_found = true;
    }
  }

  return trigger_found;
}

} // namespace cml
