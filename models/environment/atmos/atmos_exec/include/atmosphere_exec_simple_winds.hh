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
   (Interface for the Simple Winds basic table-driven model.)

LIBRARY DEPENDENCY:
    (
     (../src/atmosphere_exec_simple_winds.cc)
    )

PYTHON_MODULE: (cml)

PROGRAMMERS:
   (
    ((Gary Turner) (OSR) (July 2018) (ANTARES)
       (New implementation))
   )
********************************************************************************/

#ifndef CML_ATMOSPHERE_EXEC_SIMPLE_WINDS_HH
#define CML_ATMOSPHERE_EXEC_SIMPLE_WINDS_HH

#include "atmosphere_exec_atmos_base.hh"
#include "cml/models/environment/atmos/atmosphere_models/simple_lookup_wind/include/simple_lookup_wind.hh"

namespace cml {

class AtmosExecOutput;
class ExtendedPlanetaryDerivedState;

class AtmosphereExec_SimpleLookupWind : public AtmosphereExec_AtmosWindsBase
{
 public:
  enum TopoType {
    Topodetic = 0,  // referenced to the ellipsoid; perpendicular
    Topocentric = 1,// referenced to the ellipsoid, pointing to planet-center
    Spherical = 2,  // referenced to the spheroid, pointing to planet-center
  };

 protected:
  // External references:
  SimpleLookupWind & wind_table; /* (--) Simple table-driven wind model. */

  // Internal working variables
 public:
  TopoType  wind_components_type{Topodetic}; /* (--)
         specification of how to interpret the output data coming from the
         wind-table.  Default: Topodetic. */
 protected:
  TopoType altitude_type{Topodetic}; /* (--)
         specification of how to interpret the altitude data in the
         wind-table.  Default: Topodetic. */
  double altitude_at_prev_update{0.0}; /* (m)
         altitude at which table was last processed. */
  const double * altitude_ptr; /* (--)
         pointer to the appropriate altitude from planet_state, according to
         the setting of the altitude_type. */

  public:

    AtmosphereExec_SimpleLookupWind(
                         SimpleLookupWind              & wind_table_in,
                         ExtendedPlanetaryDerivedState & planet_state_in,
                         AtmosExecOutput               & master_output);
    ~AtmosphereExec_SimpleLookupWind() override = default;
    AtmosphereExec_SimpleLookupWind (const AtmosphereExec_SimpleLookupWind&) = delete;
    AtmosphereExec_SimpleLookupWind & operator = (const AtmosphereExec_SimpleLookupWind&) = delete;

    void activate() override;
    void deactivate() override;
    bool initialize_winds() override {wind_table.initialize();
                                              return true;}
    void update_winds() override;

    void set_altitude_type(TopoType type);
};

} // namespace cml

#endif
