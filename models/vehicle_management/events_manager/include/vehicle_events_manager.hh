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
   (Skeletal implementation of a template-based events management system to
    repalce the python-based Trick-events.)

ASSUMPTIONS AND LIMITATIONS:
 ((Assumption : This class is a skeletal implementation of an events manager.
       Any project using this implementation must identify the events to be
       managed in the project, and declare them in an inherited version of
       this class.)
  (Assumption : This is an abstract class; the intent is that this
       be used as a base-class, with a project-specific implementation being
       derived from it.)
 )

LIBRARY DEPENDENCIES:
   (../src/vehicle_events_manager.cc)

PYTHON_MODULE: (cml)

PROGRAMMERS:
   (((Gary Turner) (OSR) (October 2014) (Antares))
   )
 ******************************************************************************/

#ifndef CML_VEHICLE_EVENTS_MANAGER_HH
#define CML_VEHICLE_EVENTS_MANAGER_HH

#include<list>

#include "cml/models/vehicle_management/events_manager/include/watch_values_base_core.hh"

namespace cml {

/*****************************************************************************
VehicleEventsManager
Purpose:(Collection of all sets of watch-values.)
 ******************************************************************************/
class VehicleEventsManager
{
 public:
  // Instances of the events go here, e.g.
  // WatchValuesBase<int>              dummy_event; // (--) example
  // WatchValuesAdjustLogging<double>  logging_rate_change; /* (--) another

 protected:
  std::list<WatchValuesBaseCore *> active_watches;
  std::list<WatchValuesBaseCore *> all_watches;

 public:
  VehicleEventsManager() = default;
  virtual ~VehicleEventsManager() = default;
  VehicleEventsManager (const VehicleEventsManager& rhs) = delete;
  VehicleEventsManager& operator = (const VehicleEventsManager& rhs) = delete;

  virtual void initialize(); // Second part of init sequence, called late.
  virtual void update();
  virtual void execution_follow_up() = 0;

  void register_watch(WatchValuesBaseCore & watch) {all_watches.push_back(&watch);}
};

} // namespace cml

#endif
