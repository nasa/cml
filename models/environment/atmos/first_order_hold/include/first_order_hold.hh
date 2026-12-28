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

/******************************** TRICK HEADER **********************************
PURPOSE:
    (Data structure for FirstOrderHold.)

LIBRARY DEPENDENCY:
    ((../src/first_order_hold.cc))

PYTHON_MODULE: (cml)

PROGRAMMERS:
   (
    ((Gary Turner) (OSR) (Oct 2014) (Antares))
   )
********************************************************************************/

#ifndef CML_FIRST_ORDER_HOLD_HH
#define CML_FIRST_ORDER_HOLD_HH

#include "cml/models/environment/atmos/atmos_exec/include/atmosphere_exec_out.hh"
#include "cml/models/dynamics/state_descriptors/extended_planetary_derived_state/include/extended_planetary_derived_state.hh"

namespace cml {

class FirstOrderHold {
 public:
  bool FO_hold{false};            /* (--) First order holding will be performed */

 protected:
  bool FO_init{false}; /* (--) First order holding is initialized */
  double reference_time{0.0}; /* (s)  time at most recent atmos exec call */
  double previous_hold_time{0.0}; /* (s)  time the hold was last called */
  double slope_valid_time{0.0}; /* (s)  time interval for which the slope is valid */

  double reference_wind[3]{}; /* (m/s) 
        wind velocity at most recent atmos exec call. */
  double slope_reference_wind[3]{}; /* (m/s) 
        wind velocity at atmos_exec call previous to reference_wind. */
  double slope[3]{}; /* (m/s2)  time gradient of wind */

 public:
  FirstOrderHold( const double & dyn_time_in,
                  const ExtendedPlanetaryDerivedState & planet_state_in,
                  AtmosExecOutput & atmos_output_in);
  virtual ~FirstOrderHold() = default;
  FirstOrderHold (const FirstOrderHold&) = delete;
  FirstOrderHold & operator = (const FirstOrderHold&) = delete;

  void activate();
  void deactivate();
  void update();

 protected:
  const double & dyn_time; /* (s) reference to simulation dynamic time. */
  const ExtendedPlanetaryDerivedState & planet_state; /* (--)
           reference to vehicle's planet-state.*/
  AtmosExecOutput & out;   /* (--) reference to atmos-exec output struct */
};

} // namespace cml

#endif
