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
PURPOSE: (Standalone front-end to the aerodynamics data tables.
          The AeroTableSet is a specific case of the more generic
          TableLookupSet, with the intent specifically focused on
          data tables representing aerodynamics.
          The AeroTableSetBase provides the actual content,and is
          inherited into AeroTableSet to provide the interface with the
          AeroExecutiveTable.)

PYTHON_MODULE: (cml)

PROGRAMMERS:
  (((Gary Turner) (OSR) (Dec 2015) (Antares) (initial version))
   ((Gary Turner) (OSR) (June 2016) (Antares) (Refactor))
   ((Brent Caughron) (OSR) (Dec 2020) (Antares) (Code Review and IV&V)))
*******************************************************************************/

#ifndef CML_AERO_TABLE_SET_HH
#define CML_AERO_TABLE_SET_HH
#include<string>

#include "aero_table_set_base.hh"
#include "aero_executive_table.hh"

namespace cml {

class AeroTableSet: public AeroTableSetBase
{
public:
  AeroTableSet( const std::string & name_in,
                AeroExecutiveTable & exec_table)
  :
  AeroTableSetBase( name_in,
                    exec_table.coefficients,
                    exec_table.uncertainty)
  {
    // AeroExecutiveTable determines which table-set to use, so turn all
    // table-sets off initially.
    active = false;
    // Add this table to the executive list for later selection:
    exec_table.add_table(this);
  }
  AeroTableSet (const AeroTableSet &) = delete;
  AeroTableSet & operator = (const AeroTableSet &) = delete;
};

} // namespace cml

#endif
