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
  (Manages injection of a fixed-value fault.)

PROGRAMMERS:
  (((Andrew Spencer)  (OSR) (June 2015) (CR3333) (Initial version))
   ((Daniel Ghan) (OSR) (October 2021) (Antares) (Refactor for V&V)))
############################################################################*/
#include "../include/fault.hh"
#include "../include/fault_overwrite.hh"
#include <string>

namespace cml {

/*****************************************************************************
Name: set_param
Purpose:
  Template specialization of the class-template method set_param:
  - T=bool : instead of setting the faulted value to the specified double,
      or the static-cast of double-to-bool, set to:
      - true for all values > 0
      - false for all values <= 0
      Note -- this supports passing in bool arguments which will be
              cast to 0.0 and 1.0
*****************************************************************************/
template<>
bool FaultOverwrite<bool>::set_param( const std::string& param_name,
                                      double val_,
                                      [[maybe_unused]] bool reset_nominal)
{
  if (param_name == "value") {
    faulted_value = (val_ > 0);
    return true;
  }
  // else
  return Fault::set_param(param_name, val_);
}

} // namespace cml
