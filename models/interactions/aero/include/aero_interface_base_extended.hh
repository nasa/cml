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
  (Define baseline interface between AeroExec managers and executors.)

PYTHON_MODULE: (cml)

PROGRAMMERS:
  (((Gary Turner) (OSR) (June 2016) (Antares) (New))
   ((Brent Caughron) (OSR) (Dec 2020) (Antares) (Code Review and IV&V)))
*******************************************************************************/

#ifndef CML_AERO_INTERFACE_BASE_EXTENDED_HH
#define CML_AERO_INTERFACE_BASE_EXTENDED_HH

#include "cml/models/dynamics/state_descriptors/atmos_rel_state/include/atmos_relative_state.hh"

#include "aero_interface_base.hh"
#include "aero_environment.hh"

namespace cml {

/*******************************************************************************
AeroInterfaceExtended
Purpose:(Common elements for the Table-lookup and Api options.)
*******************************************************************************/
class AeroInterfaceBaseExtended : public AeroInterfaceBase
{
public:
  /***************************************************************************/
  // Additional inputs
  /***************************************************************************/
  AeroEnvironment  environment; /* (--)
          References to numerous environment variables.*/

  AeroInterfaceBaseExtended( AtmosRelativeState & atmos_rel_state_in,
                             const double & geod_alt_in,
                             const double * const cg_position_in,
                             const double * const true_body_rates_in)
    :
    AeroInterfaceBase( atmos_rel_state_in,
                       geod_alt_in),

    environment( atmos_rel_state.dynamic_pressure,
                 atmos_rel_state.mach_number,
                 atmos_rel_state.total_angle_of_attack,
                 atmos_rel_state.angle_of_attack,
                 atmos_rel_state.angle_of_sideslip,
                 atmos_rel_state.phi_roll,
                 atmos_rel_state.free_stream_vel_mag,
                 cg_position_in,
                 true_body_rates_in)
  { }

  AeroInterfaceBaseExtended (const AeroInterfaceBaseExtended &) = delete;
  AeroInterfaceBaseExtended & operator = (const AeroInterfaceBaseExtended &) = delete;
};

} // namespace cml

#endif
