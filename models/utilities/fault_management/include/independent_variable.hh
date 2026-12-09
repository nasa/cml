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
  (Individual variable class)

LIBRARY DEPENDENCY:
  ((../src/independent_variable.cc))

PYTHON_MODULE: (cml)

PROGRAMMERS:
  (((Andrew Spencer)  (OSR) (June 2015) (CR3333) (Initial version))
   ((Daniel Ghan) (OSR) (October 2021) (Antares) (Refactor for V&V)))
############################################################################*/
#ifndef CML_INDEPENDENT_VARIABLE_HH
#define CML_INDEPENDENT_VARIABLE_HH

#include "untyped_variable.hh"
#include "cml/models/utilities/cml_message/include/cml_message.hh"

namespace cml {

/*******************************************************************************
FaultFunctionIndependentVariable
Purpose:(An independent variable for a function. Can be absolute or relative to
         a reference value taken at some specific time.)
*******************************************************************************/
class FaultFunctionIndependentVariable {
  public :
    FaultFunctionIndependentVariable() = default;
    ~FaultFunctionIndependentVariable();
    FaultFunctionIndependentVariable(const FaultFunctionIndependentVariable&) = delete;
    FaultFunctionIndependentVariable& operator = (
                                   const FaultFunctionIndependentVariable&) = delete;

    template<typename T> void initialize(T& var);

    void reset();

    double get_value();

    bool is_initialized() const { return initialized; }

    bool relative_value{true}; /* (--)
      If true (default), reports the value of the variable minus its reference
      value. If false, reports the value of the variable. */

  private :
    bool initialized{false}; /* (--)
      Whether the model has been successfully initialized. */
    UntypedVariableBase* variable{nullptr}; /* (--) The variable being evaluated. */
    double relative_value_init{0.0}; /* (--) The reference value. */
};


/*******************************************************************************
initialize
Purpose:(Provides the variable to be evaluated.)
*******************************************************************************/
template<typename T> void FaultFunctionIndependentVariable::initialize(T& var) {
  if (initialized) {
    message::error(__FILE__, __LINE__,
      "Fault Management Error\n",
      "Tried to initialize a FaultFunctionIndependentVariable twice!");
      return;
  }
  variable = new UntypedVariable<T>(var);
  initialized = true;
}

} // namespace cml

#endif
