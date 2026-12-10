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
  (Manages injection of a function-based fault.)

LIBRARY DEPENDENCY:
  ((../src/fault_function.cc))

PYTHON_MODULE: (cml)

PROGRAMMERS:
  (((Andrew Spencer)  (OSR) (June 2015) (CR3333) (Initial version))
   ((Daniel Ghan) (OSR) (October 2021) (Antares) (Refactor for V&V)))
############################################################################*/
#ifndef CML_FAULT_FUNCTION_HH
#define CML_FAULT_FUNCTION_HH

#include <cmath>
#include "fault.hh"
#include "fault_function_parameter.hh"
#include "cml/models/utilities/cml_message/include/cml_message.hh"

namespace cml {

/*******************************************************************************
FaultFunctionBase
Purpose:(Allows access to most members of FaultFunction without knowing the
         type of the variable being faulted.)
*******************************************************************************/
class FaultFunctionBase : public Fault, public FaultFunctionParameter {
  public:
    enum FunctionType {
      Linear,
      Sinewave,
      Squarewave,
      Trianglewave
    };

    FaultFunctionBase() = default;
    ~FaultFunctionBase() override = default;
    FaultFunctionBase(const FaultFunctionBase&) = delete;
    FaultFunctionBase& operator = (const FaultFunctionBase&) = delete;

    void initialize() override;
    void reset() override;
    void overwrite_value() override = 0;
    bool set_param(const std::string& param_name,
                   double value,
                   bool modify_nominal_with_rate = false) override;

    FunctionType type{Linear}; /* (--)
      The type of function to add to the fault variable. */

// SWIG doesn't respect deleted copy constructors or assignment operators if you
// include an instance of a class you're inheriting from as a member variable
// without this guard.
#ifdef SWIG
%immutable;
#endif
    // Periodic function parameters
    FaultFunctionParameter frequency; /* (--)
      The frequency of the periodic functions as a linear function of some
      independent variable. Note: the unit of the value returned by
      get_value() is the inverse of the unit of the independent variable. */
    FaultFunctionParameter amplitude; /* (--)
      The amplitude of the periodic functions as a linear function of some
      independent variable. Note: the unit of the value returned by get_value()
      is the same as the unit of the fault variable. */
    FaultFunctionParameter phase_offset; /* (--)
      The phase offset of the periodic functions as a linear function of some
      independent variable. Note: the model treats phase such that the model
      is cyclic with a phase shift of 1.0. The phase-offset represents the
      fraction of a period, not a measure of radians or degrees.*/
#ifdef SWIG
%mutable;
#endif

  protected:
    double freq_int{0.0}; /* (--)
      Double the integral of the frequency with respect to the independent
      variable. Used internally as part of the independent variable of periodic
      functions. */
    double ind_prev{0.0}; /* (--) The previous value of the independent variable. */
    double freq_prev{0.0}; /* (--) The previous value of the frequency. */
};


/*******************************************************************************
FaultFunction
Purpose:(Manages injection of a function-based fault.)
*******************************************************************************/
template<typename T> class FaultFunction : public FaultFunctionBase {
  public :

    explicit FaultFunction(T& var) : variable(var) {}
    ~FaultFunction() override = default;
    FaultFunction(const FaultFunction&) = delete;
    FaultFunction& operator = (const FaultFunction&) = delete;

    void overwrite_value() override;

  private :
    T& variable; /* (--) The variable to fault. */
};



/*******************************************************************************
overwrite_value
Purpose:(Injects the fault.)
*******************************************************************************/
template<typename T> void FaultFunction<T>::overwrite_value() {
  const double ind = ind_variable.get_value();
  if (type == Linear) {
    variable += nominal + rate * ind;
  } else {
    const double freq = frequency.get_value();
    // phase = (phase offset) + integral(frequency d(ind_variable))
    // Use a trapezoidal approximation for integration.
    // See documentation for derivation.
    // In documentation, freq_int is represented by F_i
    freq_int += (freq + freq_prev) * (ind - ind_prev) / 2;
    ind_prev = ind;
    freq_prev = freq;

    const double A = amplitude.get_value();
    const double psi = phase_offset.get_value();
    const double phi = psi + freq_int;
    switch (type) {
      case Sinewave:
        variable += A * std::sin(2 * M_PI * phi);
        break;
      case Squarewave:
        variable += (phi - round(phi)) < 0.0 ? -A : A;
        break;
      case Trianglewave: {
        variable += A * (4.0 * std::abs(phi + 0.25 - round( phi + 0.25)) - 1);
        break;
      }
      case Linear:
        // Impossible to get here since we already handled this above, but included
        // for completeness.
      default:
        message::error(__FILE__, __LINE__,
          "Fault Management Error\n",
          "Invalid FunctionType enumeration in fault <", name, "> \n"
          "Disabling the fault.\n");
        initialized = false;
    }
  }
}

} // namespace cml

#endif
