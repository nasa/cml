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

LIBRARY DEPENDENCY:
  (../src/fault_overwrite.cc)

PYTHON_MODULE: (cml)

PROGRAMMERS:
  (((Andrew Spencer)  (OSR) (June 2015) (CR3333) (Initial version))
   ((Daniel Ghan) (OSR) (October 2021) (Antares) (Refactor for V&V)))
############################################################################*/
#ifndef CML_FAULT_OVERWRITE_HH
#define CML_FAULT_OVERWRITE_HH

#include "fault.hh"

namespace cml {

/*******************************************************************************
FaultOverwrite
Purpose:(Manages injection of a fixed-value fault.)
*******************************************************************************/
template <typename T>
class FaultOverwrite : public Fault {
 private:
  T& variable; /* (--) Reference to the variable to fault. */
 public:
  T faulted_value {}; /* (--) The faulted value of the variable. */

  explicit FaultOverwrite(T& var)
    :
    variable(var)
  {}
  ~FaultOverwrite() override = default;
  FaultOverwrite(const FaultOverwrite&) = delete;
  FaultOverwrite& operator = (const FaultOverwrite&) = delete;

  void overwrite_value() override { variable = faulted_value; }

  bool set_param(const std::string& param_name, double val_, bool reset_nominal) override;
};


/*******************************************************************************
set_param
Purpose:(Generic method for setting fault parameters. For this type of fault,
         can be used to set the faulted value.)
*******************************************************************************/
template<typename T>
bool FaultOverwrite<T>::set_param(
  const std::string& param_name,
  double val_,
  bool reset_nominal)
{
  (void)reset_nominal;
  if (param_name == "value") {
    faulted_value = val_;
    return true;
  }
  // else
  return Fault::set_param(param_name, val_);
}
/******************************************************************************/
template<>
bool FaultOverwrite<bool>::set_param( const std::string& param_name,
                                      double val_,
                                      bool reset_nominal);

} // namespace cml

#endif
