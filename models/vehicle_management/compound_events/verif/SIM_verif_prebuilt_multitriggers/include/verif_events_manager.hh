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
  cml::EventTrigger<double> trigger_arm0;
  cml::EventTrigger<double> trigger_arm1;
  cml::EventTrigger<double> trigger_arm2;
  cml::EventTrigger<double> trigger_disarm0;
  cml::EventTrigger<double> trigger_disarm1;
  cml::EventTrigger<double> trigger_disarm2;
  cml::EventTrigger<double> trigger_act0;
  cml::EventTrigger<double> trigger_act1;
  cml::EventTrigger<double> trigger_act2;

  cml::CompoundEvent event;


  VerifCompoundEventsManager (SampleSimData & sim_data)
    :
    cml::CompoundEventsManager(sim_data.time),

    trigger_arm0(    sim_data.time),
    trigger_arm1(    sim_data.time),
    trigger_arm2(    sim_data.time),
    trigger_disarm0( sim_data.time),
    trigger_disarm1( sim_data.time),
    trigger_disarm2( sim_data.time),
    trigger_act0(    sim_data.time),
    trigger_act1(    sim_data.time),
    trigger_act2(    sim_data.time),

    event( sim_data.time)

  {
    trigger_arm0.set_watch( sim_data.trigger_var_arm[0], 1.2);
    trigger_arm0.comparison_logic = cml::EventTriggerBase::GE;
    trigger_arm0.multi_shot = true;
    /****/
    trigger_arm1.set_watch( sim_data.trigger_var_arm[1], 2.3);
    trigger_arm1.comparison_logic = cml::EventTriggerBase::GT;
    trigger_arm1.multi_shot = true;
    /****/
    trigger_arm2.set_watch( sim_data.trigger_var_arm[2], 3.4);
    trigger_arm2.comparison_logic = cml::EventTriggerBase::LT;
    trigger_arm2.multi_shot = true;
    /****/
    trigger_disarm0.set_watch( sim_data.trigger_var_disarm[0], 1.2);
    trigger_disarm0.comparison_logic = cml::EventTriggerBase::GE;
    trigger_disarm0.multi_shot = true;
    /****/
    trigger_disarm1.set_watch( sim_data.trigger_var_disarm[1], 2.3);
    trigger_disarm1.comparison_logic = cml::EventTriggerBase::GT;
    trigger_disarm1.multi_shot = true;
    /****/
    trigger_disarm2.set_watch( sim_data.trigger_var_disarm[2], 3.4);
    trigger_disarm2.comparison_logic = cml::EventTriggerBase::LT;
    trigger_disarm2.multi_shot = true;
    /****/
    trigger_act0.set_watch( sim_data.trigger_var_action[0], 1.2);
    trigger_act0.comparison_logic = cml::EventTriggerBase::GE;
    /****/
    trigger_act1.set_watch( sim_data.trigger_var_action[1], 2.3);
    trigger_act1.comparison_logic = cml::EventTriggerBase::GT;
    /****/
    trigger_act2.set_watch( sim_data.trigger_var_action[2], 0.0);
    trigger_act2.comparison_logic = cml::EventTriggerBase::Change;

    // configure the events
    event.name = "Test Event";
    event.message = "Test Event processed";
    event.delay_offset = 2;
    event.add_to_ext_bool_on( sim_data.action_assgt);

    event.arming_triggers.add_trigger(trigger_arm0);
    event.arming_triggers.add_trigger(trigger_arm1);
    event.arming_triggers.add_trigger(trigger_arm2);
    event.arming_triggers.require_all = false;

    event.disarming_triggers.add_trigger(trigger_disarm0);
    event.disarming_triggers.add_trigger(trigger_disarm1);
    event.disarming_triggers.add_trigger(trigger_disarm2);
    event.disarming_triggers.require_all = true;

    event.action_triggers.add_trigger(trigger_act0);
    event.action_triggers.add_trigger(trigger_act1);
    event.action_triggers.add_trigger(trigger_act2);
    event.action_triggers.require_all = true;

    add_event( event);

  }
  
  VerifCompoundEventsManager(const VerifCompoundEventsManager&) = delete;
  VerifCompoundEventsManager& operator=(const VerifCompoundEventsManager&) = delete;
};
#endif
