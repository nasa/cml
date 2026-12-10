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

LIBRARY DEPENDENCY:
  ((../src/trigger_group.cc))

PYTHON_MODULE: (cml)

PROGRAMMERS:
  (((Andrew Spencer)  (OSR) (June 2015) (CR3333) (Initial version))
   ((Daniel Ghan) (OSR) (October 2021) (Antares) (Refactor for V&V)))
############################################################################*/
#ifndef CML_TRIGGER_GROUP_HH
#define CML_TRIGGER_GROUP_HH

#include "trigger.hh"
#include <list>
#include <string>

namespace cml {

/*******************************************************************************
TriggerGroup
Purpose:(A group of fault triggers.)
*******************************************************************************/
class TriggerGroup {
  public :

    TriggerGroup() = default;
    virtual ~TriggerGroup() = default;
    TriggerGroup(const TriggerGroup&) = delete;
    TriggerGroup& operator = (const TriggerGroup&) = delete;

    ////    Operations    ////

    bool operate();

    void add_trigger(TriggerBase& trigger);

    bool set_trigger_enable(const std::string& trigger_name, bool enable_flag);

    ////    Attributes    ////

    bool enabled{true}; /* (--) Whether this group is enabled. */

 protected:
   std::list<std::pair<bool, TriggerBase*> > triggers; /* (--)
     List of triggers and whether they are enabled for this group. */
};

} // namespace cml

#endif
