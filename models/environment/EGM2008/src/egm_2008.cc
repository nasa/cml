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

LIBRARY DEPENDENCIES:
  ((cml/models/utilities/cml_message/src/cml_message.cc))

REFERENCE:
  (https://earth-info.nga.mil/GandG/wgs84/gravitymod/egm2008/egm08_wgs84.html
   on February 11, 2021.)

PROGRAMMERS:
  (((Gary Turner) (OSR) (Feb 2021) (Antares) (initial)))
**********************************************************************/

#include "../include/egm_2008.hh"
#include "cml/models/utilities/cml_message/include/cml_message.hh"
#include "cml/models/utilities/subscriptions/include/subscriptions.hh"

namespace cml {

/*****************************************************************************
Constructor
*****************************************************************************/
EGM2008_WGS84::EGM2008_WGS84( const double & wgs_84_lat,
                              const double & wgs_84_lon)
  :
  egm_table(delta_altitude),
  tiv_lat(wgs_84_lat),
  tiv_lon(wgs_84_lon, TableIndependentVariable::WrapAround)
{}

/*****************************************************************************
initialize
Purpose:
  reads in the data, populates the tables prepares for interpolation
*****************************************************************************/
void
EGM2008_WGS84::initialize()
{
  if (!enabled) {
    return;
  }

  load_data();
  table_set.subscribe();
  table_set.initialize();

  if (!table_set.is_active()) {
    message::error(
      __FILE__,__LINE__,"Table-initialization error.\n",
      "Error in initializing the lookup table.\n"
      "EGM2008 Geoid cannot be constructed.\n"
      "Initialization failed.\n");
    return;
  }
  SubscriptionBase::initialize();
  update();
}

/*****************************************************************************
update
Purpose:
  Process the table-lookup
*****************************************************************************/
void
EGM2008_WGS84::update()
{
  if (!active) {
    return;
  }

  table_set.update();
}

} // namespace cml
