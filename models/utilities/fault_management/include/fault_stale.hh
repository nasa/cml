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
  (Manages injection of a stale-value fault.)

PYTHON_MODULE: (cml)

PROGRAMMERS:
  (((Andrew Spencer)  (OSR) (June 2015) (CR3333) (Initial version))
   ((Daniel Ghan) (OSR) (October 2021) (Antares) (Refactor for V&V)))
############################################################################*/
#ifndef CML_FAULT_STALE_HH
#define CML_FAULT_STALE_HH

#include "fault.hh"

namespace cml {

/*******************************************************************************
FaultStale
Purpose:(Manages injection of a stale-value fault.)
*******************************************************************************/
template<typename T> class FaultStale : public Fault {
  public :
    explicit FaultStale(T& var);
    ~FaultStale() override = default;
    FaultStale(const FaultStale&) = delete;
    FaultStale& operator = (const FaultStale&) = delete;

    void overwrite_value() override;

    void reset() override { stale_value = variable;
                            Fault::reset();}

    T stale_value; /* (--)
      The value to which the variable is set when it's faulted. */

  private:
    T& variable; /* (--) The variable to fault. */
};


template<typename T>
FaultStale<T>::FaultStale(T& var) :
  variable(var)
{}


/*******************************************************************************
overwrite_value
Purpose:(Injects the fault.)
*******************************************************************************/
template<typename T> void FaultStale<T>::overwrite_value() {
  variable = stale_value;
}

} // namespace cml

#endif
