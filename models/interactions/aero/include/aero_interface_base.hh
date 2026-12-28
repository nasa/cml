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

/*******************************************************************************
PURPOSE:
  (Header file for AeroInterfaceBase C++ class)

LIBRARY DEPENDENCY:
  ((../src/aero_interface_base.cc))

PYTHON_MODULE: (cml)

PROGRAMMERS:
  (((Gary Turner) (OSR) (June 2016) (Antares) (new))
   ((Brent Caughron) (OSR) (Dec 2020) (Antares) (Code Review and IV&V)))
*******************************************************************************/

#ifndef CML_AERO_INTERFACE_BASE_HH
#define CML_AERO_INTERFACE_BASE_HH

#include "cml/models/utilities/subscriptions/include/subscriptions.hh"
#include "cml/models/dynamics/state_descriptors/atmos_rel_state/include/atmos_relative_state.hh"

#include "aero_interface_output.hh"
#include "aero_executive_base.hh"

namespace cml {

/*******************************************************************************
AeroInterfaceBase
Purpose: (Abstract class providing the base for the AeroInterface options.)
*******************************************************************************/
class AeroInterfaceBase : public SubscriptionBase
{
protected:
  /***************************************************************************/
  // References to external models, used as control-inputs
  /***************************************************************************/
  AtmosRelativeState     & atmos_rel_state; /* (--)
       The atmospheric relative state for this vehicle.
       Non-const to allow for subscription management.*/
  const double & geodetic_altitude;     /* (m)
       Geodetic altitude, used for switching the model on/off. */

  /***************************************************************************/
  // Internal variables
  /***************************************************************************/
  AeroExecutiveBase * executive_ptr{nullptr}; /* (--) 
       A pointer to the currently-used executive.*/

public:
  /***************************************************************************/
  // User-settable inputs
  /***************************************************************************/
  bool disable_aero_moments{false}; /* (--) self-explanatory */
  bool disable_aero_damping{false}; /* (--) self-explanatory */
  double max_atmos_altitude{3.5E6}; /* (m)  Only activate if at a sensible altitude. */

  /***************************************************************************/
  // Outputs
  /***************************************************************************/
  AeroInterfaceOutput output; /* (--) output of the model. */

  AeroInterfaceBase( AtmosRelativeState & atmos_rel_state_in,
                     const double       & geodetic_altitude_in);

  ~AeroInterfaceBase() override = default;

  AeroInterfaceBase (const AeroInterfaceBase &) = delete;
  AeroInterfaceBase & operator = (const AeroInterfaceBase &) = delete;

  virtual void update() = 0;

protected:
  void activate() override;
  void deactivate() override;
};

} // namespace cml

#endif
