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
  (Manages injection of a scale-factor fault.)

PYTHON_MODULE: (cml)

PROGRAMMERS:
  (((Andrew Spencer)  (OSR) (June 2015) (CR3333) (Initial version))
   ((Daniel Ghan) (OSR) (October 2021) (Antares) (Refactor for V&V)))
############################################################################*/
#ifndef CML_FAULT_SCALE_HH
#define CML_FAULT_SCALE_HH

#include "fault.hh"

namespace cml {

/*******************************************************************************
FaultScale
Purpose:(Manages injection of a scale-factor fault.)
*******************************************************************************/
template<typename T> class FaultScale : public Fault {
  public :
    explicit FaultScale(T& var);
    ~FaultScale() override = default;
    FaultScale(const FaultScale&) = delete;
    FaultScale& operator = (const FaultScale&) = delete;

    void overwrite_value() override;

    bool set_param(const std::string& param_name, double value, bool reset_nominal) override;

    T scale_factor; /* (--)
      The scale value to apply to the variable when it's faulted. */

  private:
    T& variable; /* (--) The variable to fault. */
};


template<typename T>
FaultScale<T>::FaultScale(T& var) :
  scale_factor(0.0),
  variable(var)
{}


/*******************************************************************************
overwrite_value
Purpose:(Injects the fault.)
*******************************************************************************/
template<typename T> void FaultScale<T>::overwrite_value() {
  variable *= scale_factor;
}


/*******************************************************************************
set_param
Purpose:(Generic method for setting parameters. For this type of fault, can be
         used to set the scale value.)
*******************************************************************************/
template<typename T>
bool FaultScale<T>::set_param(const std::string& param_name, double value, bool reset_nominal) {
  (void)reset_nominal;
  if (param_name == "scale_factor") {
    scale_factor = value;
  } else {
    return Fault::set_param(param_name, value);
  }

  return true;
}

} // namespace cml

#endif
