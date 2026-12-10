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

/*******************************TRICK HEADER******************************
PURPOSE:
  (This model computes the offset between the WGS-84 ellipsoid and the
   EGM-2008 geoid.)

REFERENCE:
  (https://earth-info.nga.mil/GandG/wgs84/gravitymod/egm2008/egm08_wgs84.html
   on February 11, 2021.)

LIBRARY DEPENDENCY:
 ((../src/egm_2008.cc)
  (../src/egm_2008_data.cc)

PYTHON_MODULE: (cml)

PROGRAMMERS:
  (((Gary Turner) (OSR) (Feb 2021) (Antares) (initial)))
**********************************************************************/
#ifndef CML_EGM_2008_HH
#define CML_EGM_2008_HH

#include "cml/models/utilities/subscriptions/include/subscriptions.hh"
#include "cml/models/utilities/table_interp_cpp/include/generic_multi_input_table.hh"
#include "cml/models/utilities/table_interp_cpp/include/table_independent_variable.hh"
#include "cml/models/utilities/table_interp_cpp/include/table_lookup_set.hh"

namespace cml {

// JEOD Dependencies


/*****************************************************************************
EGM2008_WGS84
  Provides the daata lookup and interpolation algorithm for generating the
  delta between the WGS-84 ellipsoid and EGM-2008 geoid as a function of
  latitude and longitude.
*****************************************************************************/
class EGM2008_WGS84 : public SubscriptionBase
{
 public:
  double   delta_altitude{0}; /* (m)
      Altitude of EGM2008 Geoid wrt WGS-84 ellipsoid.*/

 protected:
  TableLookupSet           table_set; /* (--) Interpolation table manager */
  GenericMultiInputTable   egm_table; /* (--) Geoid height table */
  TableIndependentVariable tiv_lat; /* (--) Lookup table latitude */
  TableIndependentVariable tiv_lon; /* (--) Lookup table longitude */


 public:
  EGM2008_WGS84( const double & wgs_84_lat,
                 const double & wgs_84_lon);
  ~EGM2008_WGS84() override = default;
  EGM2008_WGS84 (const EGM2008_WGS84&) = delete;
  EGM2008_WGS84& operator= (const EGM2008_WGS84&) = delete;

  void initialize() override;
  void load_data();
  void update();
};

} // namespace cml

#endif
