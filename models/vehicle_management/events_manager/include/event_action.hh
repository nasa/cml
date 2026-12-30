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
PURPOSE: (
  The concept of Event Actions was originally incorporated intrinsically
  into the WatchValues* classes, with the intention of specifying a new
  type of WatchValue (i.e. event) whenever an event was needed to perform
  a new specific action, and those actions would be defined in the
  specific_execution() method of that event.

  Two patterns emerged during the ongoing usage of events management:
  - that some events needed multiple actions
  - that more complex triggering capabilities were needed

  Using the original paradigm, when an event needed to perform multiple actions,
  a new event would have to be defined and all actions defined in its
  specific_execution method, which resulted in duplicated code.

  As more triggering capabilities were added to the model to extend the
  capabilities of WatchValuesBase (e.g WatchValuesBase2, WatchValuesDelay,
  WatchValuesSet), it was recognized that extending WatchValuesBase in
  2 directions (one for the actions and one for the triggering) was
  also problematic. Many of the specialized actions defined for simple triggering
  would also be useful for the events using enhanced triggering capabilities,
  but would require a new (redundant) implementation of the exact same
  action-capability to extend one of the triggering-extended classes
  (that, or get diamond inheritance).

  So the EventAction concept was added to the WatchValuesBaseCore class.

  However, that means that the configuration of the event-actions is now
  encapsulated in a separate entity, whereas it was directly configured in the
  event structure when actions were defined by inheriting from WatchValuesBase.
  This breaks backward compatibility.

  So the old specific watch-values classes are retained, and those capabilities
  duplicated into EventActions. These event actions can be instantiated
  independently and added to any instance of WatchValuesBase, including any of
  the triggering extensions of WatchValuesBaseCore, or any legacy action-driven
  extensions of WatchValuesBase.
  )

PROGRAMMERS:
  (((Gary Turner) (OSR) (date) (project) (comment)))
**********************************************************************/
#ifndef CML_EVENT_ACTION_HH
#define CML_EVENT_ACTION_HH

#include <list>
#include <string>
#include "trick/DataRecordGroup.hh"
#include "trick/exec_proto.h"
#include "cml/models/utilities/trick_logging/include/trick_logging.hh"

#include "event_action_base.hh"

/*****************************************************************************
EventActionSimStopNow
Purpose:
 Stops the sim
*****************************************************************************/
class EventActionSimStopNow : public EventActionBase {
 public:
  bool specific_execution() override {
    exec_set_terminate_time(exec_get_sim_time());
    return false;}
};

/*****************************************************************************
EventActionSimStopDyn
Purpose:
  Monitors a list of the "translational_dynamics" flags of all the vehicles
  in the sim, and shuts the sim down when all vehicles are finished.
  It requires that the flags be loaded onto this event's list, trans_dyn_flags.
*****************************************************************************/
class EventActionSimStopDyn : public EventActionBase {
 public:
  std::list<bool*> trans_dyn_flags;
  bool specific_execution() override {
    trans_dyn_flags.remove_if([](const bool* is_enabled){return !*is_enabled;});
    if(trans_dyn_flags.empty()) {
       exec_set_terminate_time(exec_get_sim_time());
    }
    return false;
  }
};

/*****************************************************************************
EventActionDeactivateSimObject
Purpose: Turns off all jobs in a sim object
*****************************************************************************/
class EventActionDeactivateSimObject : public EventActionBase {
 public:
   std::string simobj_name;
   bool specific_execution() override {
     exec_set_sim_object_onoff(simobj_name.c_str(), 0);
     return false;}
};

/*****************************************************************************
EventActionAdjustLogging
Purpose: Adjust logging rate across all logging groups
*****************************************************************************/
class EventActionAdjustLogging : public EventActionBase {
 protected:
  TrickLogging & logging;
 public:
  double log_cycle{1.0}; /* (s) New logging frequency */
  bool   log_now{false};   /* (--) log and reset the logging schedule immediately.*/
  explicit EventActionAdjustLogging(TrickLogging & logging_in)
    :
    logging(logging_in)
  {}
  EventActionAdjustLogging (const EventActionAdjustLogging&) = delete;
  EventActionAdjustLogging& operator = (const EventActionAdjustLogging&) = delete;

  bool specific_execution() override {
    logging.set_cycle(log_cycle);
    if (log_now) {
      logging.reset_next_call_time();
    }
    return false;
  }
};

/*****************************************************************************
EventActionAdjustLoggingGroup
Purpose:
  Adjust logging rate and enable/disable a specific group or collection of
  groups.
*****************************************************************************/
class EventActionAdjustLoggingGroup : public EventActionBase {
 protected:
  TrickLogging & logging;
 public:
  std::list< std::string> group_name_list; /* (--)
    List of group-names to be processed by this action. If there is only 1
    name, just use "group_name".*/
  std::string group_name; /* (--)
    If this is used for a specific group, this is the group name.
    If this is left empty, the intruction will be applied to all Trick
    Logging groups.*/
  bool enable_group{true}; /* (--)
    This flag is used to enable and disable the group.
    Note -- this flag can be set as part of the add_ext_bool_on/off within the
    same event that executes this action.
    Default: true (group is enabled).*/
  double log_cycle{1.0}; /* (s) New logging frequency */
  bool   log_now{false}; /* (--) log and reset the logging schedule immediately.*/
  explicit EventActionAdjustLoggingGroup(TrickLogging & logging_in)
    :
    logging(logging_in)
  {}
  EventActionAdjustLoggingGroup (const EventActionAdjustLoggingGroup&) = delete;
  EventActionAdjustLoggingGroup& operator = (
                                 const EventActionAdjustLoggingGroup&) = delete;

  bool specific_execution() override {
    if (group_name_list.empty()) {
      process_group( group_name);
    } else {
      for (const std::string & name : group_name_list) {
        process_group (name);
      }
    }
    return false;
  }

  void process_group( const std::string & group_name_)
  {
    Trick::DataRecordGroup * drg = logging.get_group( group_name_);
    if (drg != nullptr) {
      if (enable_group) {
        drg->enable();
        if (log_now && drg->freq != Trick::DR_Freq::DR_Always) {
          logging.log_now(*drg);
        }
      }
      else {drg->disable();}
      drg->set_cycle(log_cycle);
      logging.reset_next_call_time(*drg);
    }
  }
};

/*****************************************************************************
EventActionLogNow
Purpose:
  Forces logging to occur at this point in the sim without modifying
  the logging rates
*****************************************************************************/
class EventActionLogNow : public EventActionBase {
 protected:
  TrickLogging & logging;
 public:
  explicit EventActionLogNow(TrickLogging & logging_in)
     :
     logging(logging_in)
  {}
  EventActionLogNow (const EventActionLogNow& rhs) = delete;
  EventActionLogNow& operator = (const EventActionLogNow& rhs) = delete;

  bool specific_execution() override {
    logging.log_now();
    return false;
  }
};

/*****************************************************************************
EventActionLogNowGroup
Purpose:
  Forces logging to occur at this point for a named group, or groups,
  in the sim without modifying the logging rates
*****************************************************************************/
class EventActionLogNowGroup : public EventActionBase {
 protected:
  TrickLogging & logging;
 public:
  std::list< std::string> group_name_list; /* (--)
    List of group-names to be processed by this action. If there is only 1
    name, just use "group_name".*/
  std::string group_name; /* (--)
    If this is used for a specific group, this is the group name.*/

  explicit EventActionLogNowGroup(TrickLogging & logging_in)
     :
     logging(logging_in)
  {}
  bool specific_execution() override {
    if (group_name_list.empty()) {
      process_group( group_name);
    } else {
      for (const std::string & name : group_name_list) {
        process_group (name);
      }
    }
    return false;
  }

  void process_group( const std::string & group_name_)
  {
    Trick::DataRecordGroup * drg = logging.get_group( group_name_);
    if (drg != nullptr) {
      logging.log_now(*drg);
    }
  }
 private:
  EventActionLogNowGroup (const EventActionLogNowGroup& rhs) = delete;
  EventActionLogNowGroup& operator = (const EventActionLogNowGroup& rhs) = delete;
};
#endif