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
PURPOSE: (Manage the advanced compound-events)

LIBRARY DEPENDENCY:
   ((../src/compound_event_manager.cc))

PYTHON_MODULE: (cml)

PROGRAMMERS:
  (((Gary Turner) (OSR) (July 2023) (ANTARES)
    (Merging concepts found in former grok-events and CML-events))
  )
***********************************************************************/
#ifndef CML_COMPOUND_EVENT_MANAGER_HH
#define CML_COMPOUND_EVENT_MANAGER_HH

#include "cml/models/vehicle_management/events_manager/include/vehicle_events_manager.hh"
#include "cml/models/vehicle_management/events_manager/include/watch_values_base_core.hh"
#include "compound_event.hh"
#include "event_trigger.hh"
#include "trick/memorymanager_c_intf.h"
#include <utility>

namespace cml {

class CompoundEventsManager : public VehicleEventsManager
{
 protected:
  const double & time; /* (s)
    Reference to sim dynamic-time. This is used when creating new
    CompoundEvent and EventTrigger instances,
    CompoundEvent instances require a reference to time.
    EventTrigger instances require a reference to any continuous variable;
    if the Event Trigger instances are created by the manager, they will
    get a reference to time as their required reference.*/
  std::list< WatchValuesBaseCore*> allocated_events; /* (--)
    The set of events allocated on-the-fly; this instance of
    CompoundEventsManager is responsible for the memory-management cleanup /
    destruction of these event / watch-value instances.*/
  std::list<WatchValuesBaseCore*>  managed_triggers; /* (--)
    List of all triggers being managed by the manager. This list is used for:
    - at the start of each cycle all of these triggers are unlocked; when a
      trigger on this list trigger is updated, it gets locked so that it only
      gets evaluated once per cycle; this is useful if a trigger is used in
      multiple events, and especially so for multi-shot triggers monitoring
      for something like a variable reaching a maximum value.
    - when looking for a trigger by name, it is this list that gets searched.
    Events are updated from their event(s). They do not need to be included in
    this list, especially if a trigger is used in only one event.*/
  std::list<WatchValuesBaseCore*>  allocated_triggers; /* (--)
    Set of triggers allocated for use by any trigger-set.*/
  EventTriggerSet allocated_triggers_; /* (--)
    An EventTriggerSet instance used only to create and store new triggers
    when it is desirable to allocate new triggers at the manager-level for
    use in multiple events.  The other capabilities of an EventTriggerSet
    are not used by this instance.*/
 public:
  bool enabled{true}; /* (--)
    Simple enabled flag. The VehicleEventsManager base class was originally
    conceived as being a singleton within a sim, managing all basic events.
    This extension could be utilized as one of several events-managers, with
    each being configured for use during a specific mission phase.
    This flag supports the disabling of undesirable components.
    Default: true.*/

  explicit CompoundEventsManager(const double & time_);
  ~CompoundEventsManager() override;
  CompoundEventsManager( const CompoundEventsManager&) = delete;
  CompoundEventsManager& operator=( const CompoundEventsManager&) = delete;

  void initialize() override;
  void update() override;

  void add_event(WatchValuesBaseCore & event);
  CompoundEvent& create_event();
  void add_trigger(WatchValuesBaseCore* new_trigger);

  WatchValuesBaseCore * get_trigger(const std::string & name);
  void set_trigger_dbl_reference(WatchValuesBaseCore & trigger, double ref);
  void set_trigger_dbl_reference(const std::string & name, double ref);

  // void set_trigger_comparison_logic(WatchValuesBaseCore * trigger, double ref);
  // void set_trigger_comparison_logic(std::string name, double ref);

  void set_trigger_delay_offset(WatchValuesBaseCore & trigger, double ref);
  void set_trigger_delay_offset(const std::string & name, double ref);

  // Note: kludgy way to get around having an optional 3rd argument.
  // See issue #172
  template <typename T>
  EventTrigger<T>& create_trigger(const T & var,
                                  T         ref,
                                  EventTriggerBase::TriggerCondition comparison)
  {
    return create_trigger<T>(var, ref, comparison, "");
  }
  template <typename T>
  EventTrigger<T>& create_trigger(const T & var,
                                  T         ref,
                                  EventTriggerBase::TriggerCondition comparison,
                                  std::string name)
  {
    auto * new_trigger = new EventTrigger<T>(time);
    allocated_triggers.push_back( new_trigger);
    add_trigger( new_trigger);
    new_trigger->set_watch( var, ref);
    new_trigger->comparison_logic = comparison;
    new_trigger->name = std::move(name);
    new_trigger->SubscriptionBase::initialize();
    return *new_trigger;
  }

  // Note: kludgy way to get around having an optional 3rd argument.
  // See issue #172
  template <typename T>
  EventTrigger<T>& create_trigger(const T & var,
                                  const T * ref,
                                  EventTriggerBase::TriggerCondition comparison)
  {
    return create_trigger<T>(var, ref, comparison, "");
  }
  template <typename T>
  EventTrigger<T>& create_trigger(const T & var,
                                  const T * ref,
                                  EventTriggerBase::TriggerCondition comparison,
                                  std::string name)
  {
    auto * new_trigger = new EventTrigger<T>(time);
    allocated_triggers.push_back( new_trigger);
    add_trigger( new_trigger);
    new_trigger->set_watch( var, ref);
    new_trigger->comparison_logic = comparison;
    new_trigger->name = std::move(name);
    new_trigger->SubscriptionBase::initialize();
    return *new_trigger;
  }

  // Note: kludgy way to get around having an optional 3rd argument.
  // See issue #172
  template <typename T>
  EventTrigger<T>& create_trigger(const std::string& var_name,
                                  T ref,
                                  EventTriggerBase::TriggerCondition comparison)
  {
    return create_trigger<T>(var_name, ref, comparison, "");
  }
  template <typename T>
  EventTrigger<T>& create_trigger(const std::string& var_name,
                                  T ref,
                                  EventTriggerBase::TriggerCondition comparison,
                                  const std::string & name)
  {
    T* var = address_from_name(var_name, ref);
    if (var != nullptr) {
      return create_trigger(*var, ref, comparison, name);
    }
    else {
      // Return an empty trigger if the trigger can't be found from the var_name.
      auto * new_trigger = new EventTrigger<T>(time);
      return *new_trigger;
    }
  }

  // Note: kludgy way to get around having an optional 3rd argument.
  // See issue #172
  template <typename T>
  EventTrigger<T>& create_trigger(const std::string& var_name,
                                  T * ref,
                                  EventTriggerBase::TriggerCondition comparison)
  {
    return create_trigger<T>(var_name, ref, comparison, "");
  }
  template <typename T>
  EventTrigger<T>& create_trigger(const std::string& var_name,
                                  T * ref,
                                  EventTriggerBase::TriggerCondition comparison,
                                  const std::string & name)
   {
    T* var = address_from_name(var_name, *ref);
    if (var != nullptr) {
      return create_trigger(*var, ref, comparison, name);
    }
    else {
      // Return an empty trigger if the trigger can't be found from the var_name.
      auto * new_trigger = new EventTrigger<T>(time);
      return *new_trigger;
    }
  }

  // Note: kludgy way to get around having an optional 3rd argument.
  // See issue #172
  template <typename T>
  WatchValuesBase<T>& create_trigger(const T & var,
                                  T         ref,
                                  WatchValuesBaseCore::Direction direction)
  {
    return create_trigger<T>(var, ref, direction, "");
  }
  template <typename T>
  WatchValuesBase<T>& create_trigger( const T & var,
                                      T         ref,
                                      WatchValuesBaseCore::Direction direction,
                                      std::string name)
  {
    auto * new_trigger = new WatchValuesBase<T>();
    allocated_triggers.push_back( new_trigger);
    add_trigger( new_trigger);
    new_trigger->set_watch( var, ref);
    new_trigger->set_direction( direction);
    new_trigger->name = std::move(name);
    new_trigger->SubscriptionBase::initialize();
    return *new_trigger;
  }

  // Note: kludgy way to get around having an optional 3rd argument.
  // See issue #172
  template <typename T>
  WatchValuesBase<T>& create_trigger(const T & var,
                                  const T * ref,
                                  WatchValuesBaseCore::Direction direction)
  {
    return create_trigger<T>(var, ref, direction, "");
  }
  template <typename T>
  WatchValuesBase<T>& create_trigger( const T & var,
                                      const T * ref,
                                      WatchValuesBaseCore::Direction direction,
                                      std::string name)
  {
    auto * new_trigger = new WatchValuesBase<T>();
    allocated_triggers.push_back( new_trigger);
    add_trigger( new_trigger);
    new_trigger->set_watch( var, ref);
    new_trigger->set_direction( direction);
    new_trigger->name = std::move(name);
    new_trigger->SubscriptionBase::initialize();
    return *new_trigger;
  }


  // Provide SWIG with the necessary template so it can see through to the
  // layer above.
  #ifdef SWIG
  %template(create_double_trigger) create_trigger<double>;
  %template(create_int_trigger) create_trigger<int>;
  #endif

 private:
  // execution_follow_up is a pure-virtual method in VehicleEventsManager.
  // It is not needed in this type of events-manager so is defined empty.
  void execution_follow_up() override {}


  template <typename T>
  T* address_from_name(const std::string & var_name, T ref)
  {
    // Used for create_trigger(const std::string...)
    // Returns a pointer to the variable specified by var_name, or nullptr if existence checks don't pass.
    // Does some type-checking as well for the sake of warnings (which requires the type of ref, but not its value).

    REF2 * var_name_ref = ref_attributes( var_name.c_str());
    if ((var_name_ref          == nullptr) ||
        (var_name_ref->attr    == nullptr) ||
        (var_name_ref->address == nullptr)) {
      message::error(__FILE__,__LINE__,
        "Unable to find simulation variable ",var_name,
        ".\n Cannot create a trigger based on this name.\n");

      return nullptr;
    }

    std::string type = var_name_ref->attr->type_name;
    TRICK_TYPE const trick_type = var_name_ref->attr->type;
    if (trick_type == TRICK_ENUMERATED) {
      type = "int";
    }
    const std::type_info& ref_type = typeid(ref);
    if ((ref_type==typeid(int) && (trick_type != TRICK_INTEGER && trick_type != TRICK_ENUMERATED)) ||
        // (ref_type==typeid(GROK_PROP_JET_STATE) && (trick_type != TRICK_ENUMERATED)) ||
        (ref_type==typeid(double) && trick_type != TRICK_DOUBLE) ||
        (ref_type==typeid(unsigned int) && trick_type != TRICK_UNSIGNED_INTEGER) ||
        (!(ref_type==typeid(double) ||
          ref_type==typeid(int) ||
          ref_type==typeid(unsigned int))
        && trick_type != TRICK_ENUMERATED)) {
        message::warn(__FILE__,__LINE__,
          var_name," has type ", type, " (TRICK_TYPE ", std::to_string(trick_type), ") and ref has type ",ref_type.name()
          // , ".\nThese need to be the same type; otherwise the trigger will be wrong."
          );

          // types unknown to us are likely to be enumerations like GROK_PROP_JET_STATE, but having those here caused Trick-CP failures
          // 3/12/2025 Jonathan Jermstad: Added unsigned int to check
      }

    return reinterpret_cast<T*>(var_name_ref->address);
  }
};

} // namespace cml

#endif
