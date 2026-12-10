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
   (Provides the mechanism by which variables can be queued for reassignment
    upon the action of an event.

PYTHON_MODULE: (cml)

PROGRAMMERS:
   (
    ((Gary Turner) (OSR) (January 2020) (Antares))
   )
 ******************************************************************************/
#ifndef CML_EVENT_VARIABLE_ASSIGNMENT_HH
#define CML_EVENT_VARIABLE_ASSIGNMENT_HH

namespace cml {

/*****************************************************************************
EventVariableAssignmentBase
Purpoise:(Provides a convenient base class to support assignment operators
and collects instances of EventVariableAssignment and
EventVariableAssignementRef into a single polymorphic set of type VariableAssignmentBase)
*****************************************************************************/
class EventVariableAssignmentBase
{
 public:
  virtual ~EventVariableAssignmentBase() = default;
  virtual void make_assignment() = 0;
};


/*****************************************************************************
EventVariableAssignment
Purpose:(Used to set variable to a preset value)
*****************************************************************************/
template<typename T>
class EventVariableAssignment : public EventVariableAssignmentBase
{
 protected:
  T & variable;
  T   value;

 public:
  EventVariableAssignment( T & var,
                           T val)
    :
    variable(var),
    value(val)
  {}
  void make_assignment() override {variable = value;}
};

/*****************************************************************************
EventVariableAssignmentRef
Purpose:(Used to set a specified variable to the value of a target reference
        variable)
*****************************************************************************/
template<typename T>
class EventVariableAssignmentRef : public EventVariableAssignmentBase
{
 protected:
  T & variable;
  const T & value;

 public:
  EventVariableAssignmentRef( T & var,
                              const T & val)
    :
    variable(var),
    value(val)
  {}
  void make_assignment() override {variable = value;}
};

} // namespace cml

#endif
