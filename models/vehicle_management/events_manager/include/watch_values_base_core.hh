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
   (Base class of the event-classes, a.k.a. watch-value-* classes)

LIBRARY DEPENDENCIES:
   (../src/watch_values_base_core.cc)

PYTHON_MODULE: (cml)

PROGRAMMERS:
   (
    ((Gary Turner) (OSR) (October 2014) (Antares))
    ((Bingquan Wang) (OSR) (April, 2017) (Antares) (Fixed the compilation warning
                     of float-point number equality comparison))
    ((Gary Turner) (OSR) (October 2023) (ANTARES)
      (Separated from WatchValuesBase))
   )
 ******************************************************************************/

#ifndef CML_WATCH_VALUES_BASE_CORE_HH
#define CML_WATCH_VALUES_BASE_CORE_HH

#include <list>
#include <string>
#include "cml/models/utilities/subscriptions/include/subscriptions.hh"

#include "event_variable_assignment.hh"
#include "event_action_base.hh"

namespace cml {

//Forward declaration
class VehicleEventsManager;


/*****************************************************************************
WatchValuesBaseCore
Purpose:(The basic, non-type-dependent components of WatchValuesBase.
         Abstract class.
         Primary purpose is so that I can have a lsit of all instances of the
         class WatchValuesBase<*> regardless of the typename.)
*****************************************************************************/
class WatchValuesBaseCore : public SubscriptionBase {

 public:
  enum Direction {
        Undefined = -2,
        Decreasing = -1,
        Both = 0,
        Increasing = 1};
  bool multi_shot{false}; /* (--)
       Fires at every crossing versus first-crossing only (Default: Off)*/
  bool relative_to_activation{false}; /* (--)
    Flag indicating whether the reference value is to be interpreted as being
    relative to the variable-value at the time this instance was activated.
    E.g. when watching for variable increasing by some amount, the reference
    value will be made equal to that amount plus the value of variable
    recorded at activation.
    (Default:Off) */
  bool event_triggered{false}; // (--)  variable matched specified requirement.
  int  int_event_triggered{0}; // (--) output. Integer version of event_triggered.
  std::string message; /* (--)
             Message to send when event is detected and acted upon.*/
  bool add_self_to_manager_active_list{true}; /* (--)
    Flag indicates whether to automatically add this event to the manager's
    monitored list upon event activations.
    Default: true.*/
  std::string name; /* (--)
    Name, primarily for debugging purposes. May be left blank.*/
  bool locked{false}; /* (--)
    Boolean used to lock at each cycle, so each WatchValuesBase cannot be
    tested more than once per cycle. Elaborate extension of WatchValuesBaseCore
    -- such as EventTrigger -- can create false negatives if evaluated
    multiple times with the same value of the watch-variable.  */
  bool externally_managed{false}; /* (--)
    Boolean setting that bool "locked" is set to once trigger is evaluated
    true: lock after evaluation
      (commonly set when a WatchValue is added to the CompoundEventsManager's
       managed_triggers list, such as when using create_trigger(...))
    false: do not lock after evaluation, can be evaluated multiple times per
      logging cycle (default, but overriden by
      CompoundEventssManager::add_trigger(...))  */


 protected:
  Direction direction{Undefined}; // (--) trigger at reference crossing in this direction.
  double delta_record{0.0}; // (--) recorded delta between variable and reference.
  bool relative_to_activation_protected{false}; /* (--)i
    This is a protected copy of the value of the the relative_to_activation
    flag at activation. relative_to_activation is public to allow it to be
    set easily, but it should not be reverted while a WatchValue is being
    tested, so the value is recorded at activation, and this recorded value
    used during routine updates*/

  std::list<WatchValuesBaseCore *> * active_watches{nullptr}; /* --
             pointer to the list in Events Manager.*/

  std::list<bool *> ext_bool_on; /* (--)
             list of exterior models that this action turns on.*/

  std::list<bool *> ext_bool_off; /* (--)
             list of exterior models that this action turns off.*/

  std::list<SubscriptionBase *> subscribe_models; /* (--)
             list of models that this action causes subscriptions to. */

  std::list<SubscriptionBase *> unsubscribe_models; /* (--)
             list of models that this action causes unsubscriptions to. */

  std::list<SubscriptionBase *> disable_models; /* (--)
             list of models that this action causes to become disabled. */

  std::list< EventVariableAssignmentBase * > assignments; /* (--)
             list of variable assignments this action causes.*/

  std::list< EventActionBase * > actions; /* (--)
             list of encapsulated actions this action causes.*/

 public:
  WatchValuesBaseCore();
  ~WatchValuesBaseCore() override;
  WatchValuesBaseCore (const WatchValuesBaseCore& rhs) = delete;
  WatchValuesBaseCore& operator = (const WatchValuesBaseCore& rhs) = delete;

  virtual void initialize( std::list<WatchValuesBaseCore *> * active_watch_in);
  void set_direction(int arg);

  void add_to_ext_bool_on( bool & add_me) {ext_bool_on.push_back(&add_me);}
  void add_to_ext_bool_off( bool & add_me) {ext_bool_off.push_back(&add_me);}
  void add_to_subscribe(SubscriptionBase & add_me)
                                       {subscribe_models.push_back(&add_me);}
  void add_to_unsubscribe(SubscriptionBase & add_me)
                                     {unsubscribe_models.push_back(&add_me);}
  void add_to_disable(SubscriptionBase & add_me)
                                     {disable_models.push_back(&add_me);}
  template<typename T> void add_assignment( T& variable, T value)
  {
    assignments.push_back( new EventVariableAssignment<T>(variable,value));
  }
  template<typename T> void add_assignment_ref( T & variable, const T & value)
  {
    assignments.push_back( new EventVariableAssignmentRef<T>(variable,value));
  }
  void add_action( EventActionBase& action) { actions.push_back(&action);}

  virtual void set_dbl_reference(double ref) {(void)ref;}
  virtual void set_delay_offset(double ref) {(void)ref;}

  virtual bool test_crossing() = 0;
  virtual bool specific_execution(){ return false;}
  virtual void apply_complementary_changes();
};

} // namespace cml

#endif
