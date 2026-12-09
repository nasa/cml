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
Purpose:
  (Grail GRGM900C Lunar Gravity Field, 
   900x900 fully normalized gravity coefficients retrieved from the NASA
   Planetary Data System (PDS) web page 
   File: gggrx_0900c_sha.tab
   http://pds-geosciences.wustl.edu/grail/grail-l-lgrs-5-rdr-v1/grail_1001/shadr/
 
References:
  (((Lemoine, F.G., et al.)
    (GRGM900C: A degree 900 lunar gravity model from GRAIL primary and 
     extended mission data)
    (Geophys. Res. Lett., 41, 3382–3389, doi:10.1002/2014GL060027)
    (2014)))

Assumptions and Limitations:
  ((1. Gravity coefficients are fully normalized)
   (2. Gravity coefficients are static; no temporal variation.)
  )

Library Dependency:
  ((../src/GRGM900C_lunar_gravity.cc))

PYTHON_MODULE: (cml)

Programmers:
  (((Gary Turner) (OSR) (Oct 2015) (Antares)  (initial version)))
*******************************************************************************/

#ifndef CML_GRGM900C_LUNAR_GRAVITY_HH
#define CML_GRGM900C_LUNAR_GRAVITY_HH

#include "jeod/models/environment/gravity/include/spherical_harmonics_gravity_source.hh"

namespace cml {

class GRGM900C_LunarGravity
{
 public:
 enum GRGM900C_resolution {
   LOW_RES_40   = 40,
   MED_RES_150  = 150,
   HIGH_RES_400 = 400,
   MAX_RES_900  = 900};

  GRGM900C_LunarGravity( GRGM900C_resolution resolution,
                         jeod::SphericalHarmonicsGravitySource & grav_source_in);
  ~GRGM900C_LunarGravity() = default;
  GRGM900C_LunarGravity ( const GRGM900C_LunarGravity &) = delete;
  GRGM900C_LunarGravity & operator= ( const GRGM900C_LunarGravity &) = delete;
 protected:
  jeod::SphericalHarmonicsGravitySource & grav_source;
  void populate_low_res() const; // sets the lowest coefficients
  void populate_med_res() const; // sets coefficients 41-150
  void populate_high_res() const;// sets coefficients 151-400
  void populate_max_res_a() const; // sets coefficients 401-625
  void populate_max_res_b() const; // sets coefficients 626-792
  void populate_max_res_c() const; // sets coefficients 793-900
};

} // namespace cml

#endif
