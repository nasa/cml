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
  (Manages injection of a bias fault.)

PYTHON_MODULE: (cml)

PROGRAMMERS:
  (((Andrew Spencer)  (OSR) (June 2015) (CR3333) (Initial version))
   ((Daniel Ghan) (OSR) (October 2021) (Antares) (Refactor for V&V)))
############################################################################*/
#ifndef CML_FAULT_BIAS_HH
#define CML_FAULT_BIAS_HH

#include "fault.hh"

namespace cml {

/*******************************************************************************
FaultBias
Purpose:(Manages injection of a bias fault.)
*******************************************************************************/
template<typename T> class FaultBias : public Fault {
  public :

    explicit FaultBias(T& var);
    ~FaultBias() override = default;
    FaultBias(const FaultBias&) = delete;
    FaultBias& operator = (const FaultBias&) = delete;

    void overwrite_value() override;

    bool set_param(const std::string& param_name, double value, bool reset_nominal) override;

    T bias; /* (--) The bias to apply when the variable is faulted. */

  private:
    T& variable; /* (--) The variable to fault. */
};


template<typename T> FaultBias<T>::FaultBias(T& var) :
  bias(0.0),
  variable(var)
{}


/*******************************************************************************
overwrite_value
Purpose:(Injects the fault.)
*******************************************************************************/
template<typename T> void FaultBias<T>::overwrite_value() {
  variable += bias;
}


/*******************************************************************************
set_param
Purpose:(Generic method for setting fault parameters. For this type of fault,
         can be used to set the bias.)
*******************************************************************************/
template<typename T>
bool FaultBias<T>::set_param(const std::string& param_name, double value, bool reset_nominal) {
  (void)reset_nominal;
  if (param_name == "bias") {
    bias = value;
  } else {
    return Fault::set_param(param_name, value);
  }

  return true;
}

} // namespace cml

#endif
