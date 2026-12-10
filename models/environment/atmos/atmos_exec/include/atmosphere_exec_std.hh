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
   (Interface for the STD_76 atmosphere.
    Comprises atmosphere only; there is no associated winds model.)

LIBRARY DEPENDENCY:
    (
     (../src/atmosphere_exec_std.cc)
    )

PYTHON_MODULE: (cml)

PROGRAMMERS:
   (
    ((Gary Turner) (OSR) (May 2016) (ANTARES)
       (New architecture to isolate the atmospheres from the master executive))
    ((Bingquan Wang) (OSR) (May 2017) (ANATRES)
       (Tweaked the code due to the refactoring of std_atmos_1976 model))
   )
********************************************************************************/

#ifndef CML_ATMOSPHERE_EXEC_STD_HH
#define CML_ATMOSPHERE_EXEC_STD_HH

#include "atmosphere_exec_atmos_base.hh"

namespace cml {

class AtmosExecOutput;
class STD1976;

class AtmosphereExec_STD : public AtmosphereExec_AtmosBase
{
  protected:
    STD1976 & std76;             /* (--) Standard 1976 atmosphere structure */
    const double & topodetic_altitude; /* (--) reference to topodetic altitude.*/

  public:
    double hmsl{0.0}; /* (m) height above mean sea level. */

    AtmosphereExec_STD( STD1976 & std_76_in,
                        const double    & topodetic_alt,
                        AtmosExecOutput & master_output);
    ~AtmosphereExec_STD() override = default;
    AtmosphereExec_STD (const AtmosphereExec_STD&) = delete;
    AtmosphereExec_STD & operator = (const AtmosphereExec_STD&) = delete;

    bool initialize_atmos() override {return true;}
    void update_atmos() override;
};

} // namespace cml

#endif
