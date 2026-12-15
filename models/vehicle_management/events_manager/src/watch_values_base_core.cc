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
(Manages the watched variables)

LIBRARY DEPENDENCIES:
  ((cml/models/utilities/cml_message/src/cml_message.cc))

PROGRAMMERS:
(((Gary Turner) (OSR) (October 2014) (Antares))

*******************************************************************************/

#include "../include/watch_values_base_core.hh"
#include "cml/models/utilities/cml_message/include/cml_message.hh"
#include "cml/models/utilities/subscriptions/include/subscriptions.hh"
#include <list>

namespace cml {

/*****************************************************************************
Constructor
 ******************************************************************************/
WatchValuesBaseCore::WatchValuesBaseCore()
  :
  ext_bool_on(0),
  ext_bool_off(0),
  subscribe_models(0),
  unsubscribe_models(0)
{
  subscribe_name = "WatchValuesBaseCore:";
}

/*****************************************************************************
initialize
Purpose:(Sets pointers)
******************************************************************************/
void
WatchValuesBaseCore::initialize(
       std::list<WatchValuesBaseCore *> * active_watch_in)
{
  // Single-shot method.  Don't want to be calling this multiple times, the
  // push_to_active_list should only go once.
  if (initialized) {
    return;
  }
  active_watches = active_watch_in;
  // NOTE - watches can be subscribed prior to initialization.  In that case,
  // they will be activated in the call to Subscriptionbase::initialize() below
  // Watches subscribed after initialization will be activated when they get
  // subscribed.
  // When a watch is activated, it gets added to the active_watches list.
  SubscriptionBase::initialize();
}

/*****************************************************************************
apply_complementary_changes
Purpose:(Applies flags to watches and models associated with a particular
         crossing.)
*****************************************************************************/
void
WatchValuesBaseCore::apply_complementary_changes()
{
  // activate complimentary watches
  // adjust exterior models
  for (auto & x : ext_bool_on) {
    *x = true;
  }
  for (auto & x : ext_bool_off) {
    *x = false;
  }
  for (auto & x : subscribe_models) {
    x->subscribe();
  }
  for (auto & x : unsubscribe_models) {
    x->unsubscribe();
  }
  for (auto & x : disable_models) {
    x->disable();
  }
  for (auto & x : assignments) {
    x->make_assignment();
  }
  for (auto & x : actions) {
    x->specific_execution();
  }
  if (!message.empty()) {
    message::inform( __FILE__,__LINE__,
      "Event processed:\n", message, "\n\n");
  }
}

/*****************************************************************************
set_direction
Purpose:(Sets the direction.)
 ******************************************************************************/
void
WatchValuesBaseCore::set_direction( int arg)
{
  if (arg < 0) {
    direction = Decreasing;
  }
  else if ( arg > 0) {
    direction = Increasing;
  }
  else {
    direction = Both;
  }
}

/*****************************************************************************
Destructor
Purpose:()
*****************************************************************************/
WatchValuesBaseCore::~WatchValuesBaseCore()
{
  for (auto & assgt : assignments) {
    delete assgt;
  }
}

} // namespace cml
