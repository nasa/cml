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
  (Function style faults)

LIBRARY DEPENDENCIES:
  ((cml/models/utilities/cml_message/src/cml_message.cc))

PROGRAMMERS:
  (((Andrew Spencer)  (OSR) (June 2015) (CR3333) (Initial version))
   ((Daniel Ghan) (OSR) (October 2021) (Antares) (Refactor for V&V)))
############################################################################*/

#include "../include/fault.hh"
#include "../include/fault_function.hh"
#include "cml/models/utilities/cml_message/include/cml_message.hh"
#include <string>

namespace cml {

/*******************************************************************************
initialize
Purpose:(Initializes the fault.)
*******************************************************************************/
void FaultFunctionBase::initialize() {
  if (!ind_variable.is_initialized()) {
    message::error(__FILE__, __LINE__,
      "Fault Management Error\n",
      "The function fault <", name, "> has not been initialized with an independent "
      "variable.\n");
  } else {
    Fault::initialize();
  }
}


/*******************************************************************************
reset
Purpose:(Resets all the independent variables and
         initiatializes any internally-integrated values.)
*******************************************************************************/
void FaultFunctionBase::reset() {
  // Note -- if the frequency, amplitude, phase_offset components do not have
  // a dependency on an independent variable, the reset of each respective
  // variable returns with no operation.
  ind_variable.reset();
  frequency.ind_variable.reset();
  amplitude.ind_variable.reset();
  phase_offset.ind_variable.reset();

  ind_prev = ind_variable.get_value();
  freq_prev = frequency.get_value();
  freq_int = 0;

  Fault::reset();
}


/*******************************************************************************
set_param
Purpose:(Generic method for setting fault parameters. For this type of fault,
         can be used to set function parameters.)
*******************************************************************************/
bool FaultFunctionBase::set_param( const std::string& param_name,
                                   double value,
                                   bool modify_nominal_with_rate)
{
  if (param_name == "initial" ||
      param_name == "nominal" ) {
    nominal = value;
  } else if (param_name == "rate") {
    if (modify_nominal_with_rate) {
      reset_nominal_with_new_rate( value);
    }
    rate = value;
  } else if (param_name == "frequency") {
    frequency.nominal = value;
  } else if (param_name == "amplitude") {
    amplitude.nominal = value;
  } else if (param_name == "phase_offset") {
    phase_offset.nominal = value;
  } else if (param_name == "frequency_rate") {
    if (modify_nominal_with_rate) {
      frequency.reset_nominal_with_new_rate( value);
    }
    frequency.rate = value;
  } else if (param_name == "amplitude_rate") {
    if (modify_nominal_with_rate) {
      amplitude.reset_nominal_with_new_rate( value);
    }
    amplitude.rate = value;
  } else if (param_name == "phase_offset_rate") {
    if (modify_nominal_with_rate) {
      phase_offset.reset_nominal_with_new_rate( value);
    }
    phase_offset.rate = value;
  } else {
    return Fault::set_param(param_name, value);
  }

  return true;
}

} // namespace cml
