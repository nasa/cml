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
   (Interface for the DRWP atmosphere.)

LIBRARY DEPENDENCY:
    (
     (../src/atmosphere_exec_drwp.cc)
    )

PYTHON_MODULE: (cml)

PROGRAMMERS:
   (
    ((Gary Turner) (OSR) (May 2016) (ANTARES)
       (New architecture to isolate the atmospheres from the master executive))
   )
********************************************************************************/

#ifndef CML_ATMOSPHERE_EXEC_DRWP_HH
#define CML_ATMOSPHERE_EXEC_DRWP_HH

#include "atmosphere_exec_atmos_base.hh"

namespace cml {

class AtmosExecOutput;
class ExtendedPlanetaryDerivedState;
class LookupAtmosWinds;

class AtmosphereExec_Drwp : public AtmosphereExec_AtmosWindsBase
{
  protected:
    LookupAtmosWinds & DRWP_atmos; /* (--)
      Binary atmosphere-winds data reader based on Doppler Radar Wind values
      from SLS program */
    bool initialized{false}; /* (--) Internal flag to indicate that initialize has run.*/
    double altitude_at_prev_update{0.0}; /* (m)
            altitude at which DRWP was last updated. */

  public:
    AtmosphereExec_Drwp( LookupAtmosWinds              & DRWP_atmos_in,
                         ExtendedPlanetaryDerivedState & planet_state_in,
                         AtmosExecOutput               & master_output);
    ~AtmosphereExec_Drwp() override = default;
    AtmosphereExec_Drwp (const AtmosphereExec_Drwp&) = delete;
    AtmosphereExec_Drwp & operator = (const AtmosphereExec_Drwp&) = delete;

    void activate() override;
    void deactivate() override;
    bool initialize_atmos() override {return initialize();}
    bool initialize_winds() override {return initialize();}
    void update_atmos() override;
    void update_winds() override;

  protected:
    bool initialize();
};

} // namespace cml

#endif
