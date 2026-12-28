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
  (Header file for AeroInterfaceSimple C++ class)

LIBRARY DEPENDENCY:
  ((../src/aero_interface_simple.cc))

PYTHON_MODULE: (cml)

PROGRAMMERS:
  (((Gary Turner) (OSR) (March 2015) (Antares) (initial version))
   ((Gary Turner) (OSR) (June 2016)  (Antares) (refactor))
   ((Brent Caughron) (OSR) (Dec 2020) (Antares) (Code Review and IV&V)))
*******************************************************************************/

#ifndef CML_AERO_INTERFACE_SIMPLE_HH
#define CML_AERO_INTERFACE_SIMPLE_HH

#include "aero_interface_base.hh"
#include "aero_executive_simple.hh"

namespace cml {

class AtmosRelativeState;

/*******************************************************************************
AeroInterfaceSimple
Purpose:(Provides a simple aerodynamic interface to access the simple
         aero executive exclusively.)
*******************************************************************************/
class AeroInterfaceSimple : public AeroInterfaceBase
{
public:
  AeroExecutiveSimple executive; /* (--) The simple executive. */

  AeroInterfaceSimple( AtmosRelativeState & atmos_rel_state_in,
                       const double & geodetic_altitude_in,
                       const double (&T_inrtl_struc)[3][3],
                       const double & mass);
  ~AeroInterfaceSimple() override = default;
  AeroInterfaceSimple (const AeroInterfaceSimple &) = delete;
  AeroInterfaceSimple & operator = (const AeroInterfaceSimple &) = delete;

  void initialize() override;
  void update() override;
};

} // namespace cml

#endif
