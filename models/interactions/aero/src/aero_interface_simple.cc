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

/*******************************TRICK HEADER************************************
PURPOSE: ( Provides the simple interface, exclusive to simple
           non-rotating aerodynamic drag model)

PROGRAMMERS:
  (((Gary Turner) (OSR) (March 2015) (Antares) (initial version))
   ((Brent Caughron) (OSR) (Dec 2020) (Antares) (Code Review and IV&V)))
*******************************************************************************/

#include "cml/models/dynamics/state_descriptors/atmos_rel_state/include/atmos_relative_state.hh"

#include "../include/aero_interface_base.hh"
#include "../include/aero_interface_simple.hh"

namespace cml {

/*******************************************************************************
Constructor:
*******************************************************************************/
AeroInterfaceSimple::AeroInterfaceSimple(
    AtmosRelativeState & atmos_rel_state_in,
    const double & geodetic_altitude_in,
    const double (&T_inrtl_struc)[3][3],
    const double & mass)
  :
  AeroInterfaceBase( atmos_rel_state_in,
                     geodetic_altitude_in),
  executive( output,
             atmos_rel_state.dynamic_pressure,
             atmos_rel_state.free_stream_vel_unit,
             T_inrtl_struc,
             mass)
{
  executive_ptr = &executive;
}

/*******************************************************************************
initialize
Purpose: (Verifies that all pointers etc are set.)
*******************************************************************************/
void
AeroInterfaceSimple::initialize()
{
  // enabled and initialized come from AeroInterface from SubscriptionBase
  if (!enabled || initialized) {
    return;
  }
  // Initialize dependencies and then push up the inheritance chain.
  executive.initialize();
  AeroInterfaceBase::initialize();
}

/*******************************************************************************
update
Purpose: (The top level function call.)
*******************************************************************************/
void
AeroInterfaceSimple::update()
{
  //*****************************************************************
  // Check whether the aero model is enabled
  //*****************************************************************
  if (!active) {
    return;
  }
  executive.update();
}

} // namespace cml
