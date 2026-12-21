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

LIBRARY DEPENDENCY:
  ((../src/fault.cc))

PYTHON_MODULE: (cml)

PROGRAMMERS:
  (((Andrew Spencer)  (OSR) (June 2015) (CR3333) (Initial version))
   ((Daniel Ghan) (OSR) (October 2021) (Antares) (Refactor for V&V)))
############################################################################*/
#ifndef CML_FAULT_HH
#define CML_FAULT_HH

#include <list>
#include <string>
#include <cstring>

#include "cml/models/utilities/cml_message/include/cml_message.hh"

#include "trigger_group.hh"

namespace cml {

/*******************************************************************************
Fault
Purpose:(Base class for managing fault injection for a single variable.)
*******************************************************************************/
class Fault {
friend class FaultManager;
  public :

    Fault() = default;

    virtual ~Fault() = default;

    Fault(const Fault&) = delete;
    Fault& operator = (const Fault&) = delete;

    ////    Operations    ////

    virtual void initialize();

    void update();
    void disable() {was_triggered_last_pass = enabled = false;}

    void add_trigger_group(TriggerGroup& trigger_group);

    virtual bool set_param(const std::string& param_name,
                           double value,
                           bool reset_nominal = false);

  protected:
    bool is_triggered();

    virtual void overwrite_value() = 0;

    virtual void reset(){fire_count = 0;}

    ////    Attributes    ////
  public:
    bool enabled{false}; /* (--) Whether this fault is enabled. */

    std::string name; /* (--) Fault name. */

    bool is_fire_limited{false}; /* (--) Whether this fault is fire-limited. */
    unsigned long fire_limit{1}; /* (--)
      The maximum number of times a fire-limited fault can be triggered. */

  protected:
    bool initialized{false}; /* (--)
      Whether the fault has been successfully initialized. */
    std::list<TriggerGroup*> trigger_groups; /* (--)
      The fault is triggered when one of these trigger groups is triggered. */
    bool was_triggered_last_pass{false}; /* (--)
      True if the fault was triggered last timestep. Used to determine whether
      the fault should be reset. */
    unsigned long fire_count{0}; /* (--)
      The number of times a fire-limited trigger has been triggered. */
};

} // namespace cml

#endif
