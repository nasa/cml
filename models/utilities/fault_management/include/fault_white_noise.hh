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
  (Manages injection of a white-noise fault.)

PYTHON_MODULE: (cml)

PROGRAMMERS:
  (((Andrew Spencer)  (OSR) (June 2015) (CR3333) (Initial version))
   ((Daniel Ghan) (OSR) (October 2021) (Antares) (Refactor for V&V)))
############################################################################*/
#ifndef CML_FAULT_WHITE_NOISE_HH
#define CML_FAULT_WHITE_NOISE_HH

#include "fault.hh"
#include "rand_number.hh"

namespace cml {

/*******************************************************************************
FaultWhiteNoise
Purpose:(Manages injection of a white-noise fault.)
*******************************************************************************/
template<typename T> class FaultWhiteNoise : public Fault {
  public :
    explicit FaultWhiteNoise(T& var);
    ~FaultWhiteNoise() override = default;
    FaultWhiteNoise(const FaultWhiteNoise&) = delete;
    FaultWhiteNoise& operator = (const FaultWhiteNoise&) = delete;

    void overwrite_value() override;

    bool set_param(const std::string& param_name, double value, bool reset_nominal) override;

    FaultRandNumber noise; /* (--) Random number generator. */

  private:
    T& variable; /* (--) The variable to fault. */
};


template<typename T> FaultWhiteNoise<T>::FaultWhiteNoise(T& var) :
  variable(var)
{}


/*******************************************************************************
overwrite_value
Purpose:(Injects the fault.)
*******************************************************************************/
template<typename T> void FaultWhiteNoise<T>::overwrite_value() {
  variable += noise.get_random_number();
}


/*******************************************************************************
set_param
Purpose:(Generic method for setting fault parameters. For this type of fault,
         can be used to set parameters of the random number generator.)
*******************************************************************************/
template<typename T>
bool FaultWhiteNoise<T>::set_param(const std::string& param_name, double value, bool reset_nominal) {
  (void)reset_nominal;
  if (param_name == "mean") {
    noise.mean = value;
  } else if (param_name == "std_dev") {
    noise.std_dev = value;
  } else if (param_name == "min") {
    noise.lower_limit = value;
  } else if (param_name == "max") {
    noise.upper_limit = value;
  } else if (param_name == "seed") {
    noise.seed = static_cast<unsigned long>(value);
  } else {
    return Fault::set_param(param_name, value);
  }

  return true;
}

} // namespace cml

#endif
