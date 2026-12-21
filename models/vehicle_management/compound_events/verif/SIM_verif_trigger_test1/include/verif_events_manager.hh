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

/*******************************TRICK HEADER******************************
PURPOSE: (A pre-compiled, SWIG-friendly events manager)

PROGRAMMERS:
  (((Gary Turner) (OSR) (01/2024) (ANTARES) (initial)))
**********************************************************************/
#ifndef CML_VERIF_EVENTS_MANAGER_HH
#define CML_VERIF_EVENTS_MANAGER_HH

#include "../../../include/compound_event_manager.hh"
#include "sample_sim_data.hh"


class VerifCompoundEventsManager : public cml::CompoundEventsManager
{
 public:
  cml::EventTrigger<int> trigger_i;
  cml::EventTrigger<bool> trigger_b;
  cml::CompoundEvent event;

  VerifCompoundEventsManager (SampleSimData & sim_data)
    :
    cml::CompoundEventsManager(sim_data.time),
    trigger_i( sim_data.time, "integer trigger"),
    trigger_b( sim_data.time, "boolean trigger"),
    event( sim_data.time)

  {
    trigger_i.set_watch( sim_data.sim_int, (int)0);
    trigger_i.multi_shot = true;
    trigger_b.set_watch( sim_data.sim_bool, true);
    trigger_b.multi_shot = true;
    trigger_b.comparison_logic = cml::EventTriggerBase::EQ;

    // configure the events
    event.name = "Test Event";
    event.message = "Test Event processed";
    event.add_to_ext_bool_on( sim_data.action_assgt);

    event.action_triggers.add_trigger(trigger_i);
    event.action_triggers.add_trigger(trigger_b);
    event.action_triggers.require_all = true;
    event.multi_shot = true;
    event.action_triggers.multi_shot = true;
    add_event( event);
  }
  
  VerifCompoundEventsManager(const VerifCompoundEventsManager&) = delete;
  VerifCompoundEventsManager& operator=(const VerifCompoundEventsManager&) = delete;
};
#endif
