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

PROGRAMMERS:
  (((Gary Turner) (OSR) (2023/10) (ANTARES)
    (Comprehensive overhaul of event management)))
**********************************************************************/


#include <string>
#include <utility>
#include "../include/compound_event_python_interface.hh"

namespace cml {

/* Note: these are the ways in which an event can have an action added to it via
   the input file. But most of the action content can be redirected anyway,
   Available actions are:
   trick.stop -- use WatchValuesSimStop
   trick.message_publish -- use the message field in WatchValuesBaseCore
   DataRecordGroup.record  -- use WatchValuesLogNow
                               or WatchValuesAdjustLogging with "log_now = true"
                                  if also adjusting logging rate.
   DataRecordGroup.cycle   -- use WatchValuesAdjustLogging with "log_cycle = ***"
     // TODO -- do we need a DR-group specific adjuster? If so, TrickLogging has
     //         methods to hit these with specific group names rather than
     //         all-groups; current events do all-groups simultaneously but that
     //         can be easily changed/extended by adding a name field.
   DataCollectionFileWrite -- calls data_collection->output_HDF5_multiGROUP(...)
                                TODO need to provide this one.
  assignment  -- abandon this, it cannot be done safely through SWIG.
*/

void
CompoundEventPythonInterface::add_action( std::string action_name,
                                          double      action_value,
                                          std::string action_string)
{
  CompoundEventActionConfig config;
  config.name = std::move(action_name);
  config.target_value_assignment = action_value;
  config.target_string_assignment = std::move(action_string);
  actions.push_back(config);
}


void
CompoundEventPythonInterface::add_action( std::string action_name,
                                          std::string action_string)
{
  CompoundEventActionConfig config;
  config.name = std::move(action_name);
  config.target_string_assignment = std::move(action_string);
  actions.push_back(config);
}

void
CompoundEventPythonInterface::add_action( std::string action_name,
                                          double      action_value)
{
  CompoundEventActionConfig config;
  config.name = std::move(action_name);
  config.target_value_assignment = action_value;
  actions.push_back(config);
}

void
CompoundEventPythonInterface::add_action( std::string action_name,
                                          void *      target_ptr,
                                          double      action_value)
{
  CompoundEventActionConfig config;
  config.name = std::move(action_name);
  config.target_ptr = target_ptr;
  config.target_value_assignment = action_value;
  actions.push_back(config);
}

void
CompoundEventPythonInterface::add_action( std::string action_name,
                                          void *      target_ptr)
{
  CompoundEventActionConfig config;
  config.name = std::move(action_name);
  config.target_ptr = target_ptr;
  actions.push_back(config);
}

void
CompoundEventPythonInterface::add_action( std::string action_name)
{
  CompoundEventActionConfig config;
  config.name = std::move(action_name);
  actions.push_back(config);
}

} // namespace cml
