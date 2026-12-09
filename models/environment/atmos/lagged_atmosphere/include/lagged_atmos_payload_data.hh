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
   (POD class containing data describing the atmospheric state in the
   vicinity of the payload.
   This class works with LaggedAtmosWind.
   For LaggedAtmosphere or LaggedWinds, use PayloadData.)

PYTHON_MODULE: (cml)
*******************************************************************************/
#ifndef CML_LAGGED_ATMOS_PAYLOAD_DATA_HH
#define CML_LAGGED_ATMOS_PAYLOAD_DATA_HH

namespace cml {

class LaggedAtmosPayloadData {
  public:

  double altitude{0.0}; /* (m)
      Altitude of interest. This variable is used as the
      independent variable in determining the other values of atmospheric
      data.  The values that go to output are interpolated from the nodes
      using altitude as the input.  This will most commonly refer to a
      topodetic altitude, but the type of altitude is not particularly
      relevant as long as it is consistent between the type used to populate
      the nodes and the type of altitude used as the input.*/

  double density{0.0}; /* (kg/m3)
      Local atmospheric density at the payload. */

  double speed_of_sound{0.0}; /* (m/s)
      Local atmospheric speed of sound at the payload. */

  double planetodetic_wind_velocity[3]{}; /* (m/s)
      Local wind velocity at the payload, resolved in
      the payload's planetodetic NED frame. */


  // constructor
  LaggedAtmosPayloadData() = default;

  // copy-constructor
  LaggedAtmosPayloadData(const LaggedAtmosPayloadData& orig) = default;
  // copy assignment operator
  LaggedAtmosPayloadData& operator=(const LaggedAtmosPayloadData& orig) = default;
};

} // namespace cml

#endif
