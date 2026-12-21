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
  (Defines the parameters used for evaluating fault-functions when the end
  result is a linear function of an independent variable.)

LIBRARY DEPENDENCY:
  ((../src/fault_function_parameter.cc))

PYTHON_MODULE: (cml)

PROGRAMMERS:
  (((Andrew Spencer)  (OSR) (June 2015) (CR3333) (Initial version))
   ((Daniel Ghan) (OSR) (October 2021) (Antares) (Refactor for V&V)))
############################################################################*/
#ifndef CML_FAULT_FUNCTION_PARAMETER_HH
#define CML_FAULT_FUNCTION_PARAMETER_HH

#include "independent_variable.hh"

namespace cml {

/*******************************************************************************
FaultFunctionParameter
Purpose:(Returns a parameter that is a linear function of some arbitrary
         variable.)
*******************************************************************************/
class FaultFunctionParameter {

  public:
    FaultFunctionParameter() = default;
    virtual ~FaultFunctionParameter() = default;
    FaultFunctionParameter(const FaultFunctionParameter&) = delete;
    FaultFunctionParameter& operator = (const FaultFunctionParameter&) = delete;

    double get_value();
    void reset_nominal_with_new_rate(double new_rate);

    FaultFunctionIndependentVariable ind_variable; /* (--)
      The parameter's independent variable. */

    double rate{0.0}; /* (--) The slope of the linear function. */
    double nominal{0.0}; /* (--)
      The value of the parameter when the independent variable is 0. If the
      independent variable is relative, this is the initial value of the
      parameter. */
};

} // namespace cml

#endif
