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
PURPOSE: Provides the Python / SWIG-friendly interface for adding actions
         from a Python input file.()

LIBRARY DEPENDENCY:
   ((../src/compound_event_python_interface.cc))

PYTHON_MODULE: (cml)

PROGRAMMERS:
  (((Gary Turner) (OSR) (2023/10) (ANTARES)
    (Comprehensive overhaul of event management)))
**********************************************************************/
#ifndef CML_COMPOUND_EVENT_PYTHON_INTERFACE_HH
#define CML_COMPOUND_EVENT_PYTHON_INTERFACE_HH
#include <string>
#include <vector>

namespace cml {

/*****************************************************************************
CompoundEventActionConfig
Purpose:
  Provides a structure for staging the definition of an action via Python;
  contents are parsed into CompoundEventBase
*****************************************************************************/
struct CompoundEventActionConfig
{
  std::string name;
  std::string datatype;
  void * target_ptr{nullptr};
  double target_value_assignment{0.0};
  std::string target_string_assignment;
  CompoundEventActionConfig() = default;
};

/*****************************************************************************
CompoundEventTriggerConfig
Purpose:
  Provides a structure for staging the definition of a trigger via Python;
  contents are parsed into CompoundEventBase
*****************************************************************************/
struct CompoundEventTriggerConfig
{
  std::string trigger_type; /* (--) "action", "arm", "disarm"*/
  std::string var_name;
  std::string comparator_operation;
  std::string target_value;
};

/*****************************************************************************
CompoundEventPythonInterface
Purpose:
  Provides a temporary storage of configuration data for processing by
  CompoundEventManager.
*****************************************************************************/
struct CompoundEventPythonInterface
{
 public:
  std::string name;
  double      call_rate;
  bool        flag_report;
  std::vector< CompoundEventTriggerConfig > trigger_configs;
  std::vector< CompoundEventActionConfig >  actions;
  void add_action( std::string action_name, double action_value, std::string action_string);
  void add_action( std::string action_name, std::string action_string);
  void add_action( std::string action_name, double action_value);
  void add_action( std::string action_name, void* target_ptr, double action_value);
  void add_action( std::string action_name, void* target_ptr);
  void add_action( std::string action_name);
};

} // namespace cml

#endif
