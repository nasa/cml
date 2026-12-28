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
  (Header file for AeroInterfaceTable C++ class.
   This class is the front-end to the AeroExecutiveTable class.
   It does little else.)

LIBRARY DEPENDENCY:
  ((../src/aero_interface_table.cc))

PYTHON_MODULE: (cml)

PROGRAMMERS:
  (((Gary Turner) (OSR) (May 2014) (Antares) (new))
   ((Gary Turner) (OSR) (June 2016) (Antares) (refactor))
   ((Brent Caughron) (OSR) (Dec 2020) (Antares) (Code Review and IV&V)))
*******************************************************************************/

#ifndef CML_AERO_INTERFACE_TABLE_HH
#define CML_AERO_INTERFACE_TABLE_HH

#include "aero_interface_base_extended.hh"
#include "aero_executive_table.hh"

namespace cml {

class AtmosRelativeState;

/*******************************************************************************
AeroInterfaceTable
Purpose: (Provides the Table-look-up version of the Aero model.)
*******************************************************************************/
class AeroInterfaceTable : public AeroInterfaceBaseExtended
{
public:
  /***************************************************************************/
  // Input/output - Some coefficients are input from the table-lookup, others
  //                are calculated from the input values.
  /***************************************************************************/
  AeroExecutiveTable  executive; /* (--) The executable component. */

  AeroInterfaceTable( AtmosRelativeState & atmos_rel_state_in,
                      const double & geodetic_altitude_in,
                      const double * const cg_position_in,
                      const double * const true_body_rates_in,
                      const double (&T_struc_to_body_in)[3][3]);
  ~AeroInterfaceTable() override = default;
  AeroInterfaceTable (const AeroInterfaceTable &) = delete;
  AeroInterfaceTable & operator= (const AeroInterfaceTable &) = delete;

  void initialize() override;
  void update() override;
protected:
  void activate() override;
  void deactivate() override;
};

} // namespace cml

#endif
