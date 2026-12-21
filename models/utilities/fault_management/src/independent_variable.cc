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
  (Methods for an individual variable)

PROGRAMMERS:
  (((Andrew Spencer)  (OSR) (June 2015) (CR3333) (Initial version))
   ((Daniel Ghan) (OSR) (October 2021) (Antares) (Refactor for V&V)))
############################################################################*/

#include "../include/independent_variable.hh"

namespace cml {

/*****************************************************************************
Destructor
*****************************************************************************/
FaultFunctionIndependentVariable::~FaultFunctionIndependentVariable() {
    delete variable;
}

/*****************************************************************************
reset
Purpose:(Sets the reference value when the independent variable is using a
         relative-value)
*****************************************************************************/
void FaultFunctionIndependentVariable::reset() {
  if (!initialized) {
    return; // Protects against variable being nullptr.
  }
  if (relative_value) {
    relative_value_init =  variable->get_value();
  }
}


/*******************************************************************************
get_value
Purpose:(Returns either:
         - the current value of the independent variable or
         - the difference between the current value and the initial value.
         depending on the setting of the relative_value flag.)
*******************************************************************************/
double FaultFunctionIndependentVariable::get_value() {
  if (!initialized) {
    return 0.0; // Protects against Variable being nullptr.
  }

  const double absolute = variable->get_value();

  return relative_value ? absolute - relative_value_init : absolute;
}

} // namespace cml
