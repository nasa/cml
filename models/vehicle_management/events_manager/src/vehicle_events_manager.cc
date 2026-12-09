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

/*******************************************************************************
PURPOSE:
(Manages the declared events and watched variables)

PROGRAMMERS:
(((Gary Turner) (OSR) (October 2014) (Antares))
)
*******************************************************************************/

#include "../include/vehicle_events_manager.hh"
#include <list>

namespace cml {

/*****************************************************************************
initialize
Purpose:(initializes all of the watches)
******************************************************************************/
void
VehicleEventsManager::initialize()
{
  for (auto & x :all_watches) {
    if (x->is_enabled()) {
      // Note - the individual watches need to be able to see active_watches
      // so that they can add themselves as they get activated.  Hence the
      // inclusion of the active_watches argument, so that the watch can seta
      // pointer to it.
      x->initialize( &active_watches);
    }
  }
  // NOTE - Do not run update() here.  There is a chance that something is not
  //        yet initialized, and there could be a falsely triggered event.
  //        Additionally, update() gets run as one of the very first scheduled
  //        executions, so it is coming up real soon....
}

/*****************************************************************************
update
Purpose:(Checks all active watches)
******************************************************************************/
void
VehicleEventsManager::update()
{
  auto ii = active_watches.begin();
  while (ii != active_watches.end()) {
    // If the crossing is detected
    if ( (*ii)->test_crossing()) {
      // run the specific execution.  This returns a boolean value
      // which can be used to trigger additional capabilities
      if ( (*ii)->specific_execution()) {
        execution_follow_up();
      }
      // Turn on other watches and model modifications:
      (*ii)->apply_complementary_changes();
    }
    // If no longer active, erase from the list.
    // Continue the iteration in the same location, which will be the next
    // element moved 1 place to the left.
    if ( !(*ii)->is_active()) {
      ii = active_watches.erase(ii);
    }
    else {
      ++ii;
    }
  }
}

} // namespace cml
