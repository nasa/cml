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

/********************************* TRICK HEADER *******************************
PURPOSE: (Disperses the state directly.  Allows the application of dispersions
          specified in one coordinate system with nominal state values specified
          in another.)

LIBRARY DEPENDENCIES:
  ((cml/models/utilities/cml_message/src/cml_message.cc)
   (cml/models/utilities/math_utils/src/math_utils.cc))

PROGRAMMERS:
    (((Gary Turner) (OSR) (Jan 2019) (Antares) (initial)))
    )
******************************************************************************/

#include "cml/models/utilities/cml_message/include/cml_message.hh"
#include "cml/models/utilities/math_utils/include/math_utils.hh"
#include "jeod/models/dynamics/body_action/include/dyn_body_init_trans_state.hh"
#include "jeod/models/utils/math/include/vector3.hh"

#include "../include/monte_carlo_state_dispersion.hh"

namespace cml {

/*****************************************************************************
Constructor
*****************************************************************************/
MonteCarloStateDispersion::MonteCarloStateDispersion(
    jeod::DynBodyInitTransState & trans_init_in)
  :
  trans_init(trans_init_in)
{
}

/*****************************************************************************
disperse_trans_state
Purpose:(applies dispersions to the state-initialize's instance of trans-init.)
*****************************************************************************/
void
MonteCarloStateDispersion::disperse_trans_state()
{
  switch( frame){
  case Inertial:
    // Copy specified values to internal variables
    jeod::Vector3::copy( position_dispersion, position_dispersion_inertial);
    jeod::Vector3::copy( velocity_dispersion, velocity_dispersion_inertial);
    break;
  case Lvlh:
    double T_inrtl_lvlh[3][3];
    MathUtils::generate_inertial_to_lvlh( trans_init.position,
                                          trans_init.velocity,
                                          T_inrtl_lvlh);
    jeod::Vector3::transform_transpose( T_inrtl_lvlh,
                                  position_dispersion,
                                  position_dispersion_inertial);
    jeod::Vector3::transform_transpose( T_inrtl_lvlh,
                                  velocity_dispersion,
                                  velocity_dispersion_inertial);
    break;
  case UVW:
    double T_inrtl_uvw[3][3];
    MathUtils::generate_inertial_to_uvw( trans_init.position,
                                          trans_init.velocity,
                                          T_inrtl_uvw);
    jeod::Vector3::transform_transpose( T_inrtl_uvw,
                                  position_dispersion,
                                  position_dispersion_inertial);
    jeod::Vector3::transform_transpose( T_inrtl_uvw,
                                  velocity_dispersion,
                                  velocity_dispersion_inertial);
    break;
  default:
    message::fail(
      __FILE__, __LINE__, "Invalid Coordinate frame\n",
      "Specified frame option not found.\n"
      "Valid options are Inertial Lvlh, and UVW.\n");
  }
  jeod::Vector3::incr( position_dispersion_inertial,
                 trans_init.position);
  jeod::Vector3::incr( velocity_dispersion_inertial,
                 trans_init.velocity);
}

} // namespace cml
