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
  (Header file for AeroInterfaceSimpleLiftDrag C++ class)

LIBRARY DEPENDENCY:
  ((../src/aero_interface_simple_lift_drag.cc))

PYTHON_MODULE: (cml)

PROGRAMMERS:
  (((Jeremy Rea) (NASA) (March 2025) (Antares) (initial version, based on AeroInterfaceSimple)))
*******************************************************************************/

#ifndef CML_AERO_INTERFACE_SIMPLE_LIFT_DRAG_HH
#define CML_AERO_INTERFACE_SIMPLE_LIFT_DRAG_HH

#include "aero_interface_base.hh"
#include "aero_executive_simple_lift_drag.hh"

namespace cml {

class AtmosRelativeState;

/*******************************************************************************
AeroInterfaceSimpleLiftDrag
Purpose:(Provides a simple aerodynamic interface to access the simple
         aero executive exclusively.)
*******************************************************************************/
class AeroInterfaceSimpleLiftDrag : public AeroInterfaceBase
{
public:
  AeroExecutiveSimpleLiftDrag executive; /* (--) The simple executive. */

  AeroInterfaceSimpleLiftDrag( AtmosRelativeState & atmos_rel_state_in,
                       const double & geodetic_altitude_in,
                       const double (&T_inrtl_struc)[3][3],
                       const double & mass);
  ~AeroInterfaceSimpleLiftDrag() override = default;
  AeroInterfaceSimpleLiftDrag (const AeroInterfaceSimpleLiftDrag &) = delete;
  AeroInterfaceSimpleLiftDrag & operator = (const AeroInterfaceSimpleLiftDrag &) = delete;

  void initialize() override;
  void update() override;
};

} // namespace cml

#endif
