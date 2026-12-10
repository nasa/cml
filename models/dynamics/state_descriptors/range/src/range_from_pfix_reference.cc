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
Purpose:
   (Completes the calculation of range for the specific case of range from a
   fixed reference location.))

Library dependencies:
  ((cml/models/utilities/cml_message/src/cml_message.cc))

Programmers:
   (((Gary Turner) (OSR) (Sept 2014 (Initial version)))
*******************************************************************************/

#include "jeod/models/utils/math/include/vector3.hh"
#include "cml/models/utilities/cml_message/include/cml_message.hh"
#include "cml/models/utilities/math_utils/include/math_utils.hh"
#include <cmath>

#include "../include/range_computation.hh"
#include "../include/range_from_pfix_reference.hh"

namespace cml {

/*****************************************************************************
Constructor
*****************************************************************************/
RangeFromPfixReference::RangeFromPfixReference(
  const jeod::PlanetFixedPosition & state_in)
  :
  RangeComputation(state_in) // pass-through
{
  set_direction = true;
}


/*****************************************************************************
set_reference_data
Purpose:(sets the data for the reference_point and assigns it to the origin)
*****************************************************************************/
void
RangeFromPfixReference::set_reference_data()
{
  RangeComputation::set_reference_data();
  if (!ref_point_set) {
    return;
  }
  if (use_polar_direction) {
    origin_sin_lat = ref_sin_lat;
    origin_cos_lat = ref_cos_lat;
    origin_longitude = reference_data.sphere_coords.longitude;

    origin_sin_azimuth = std::sin(reference_data.azimuth);
    origin_cos_azimuth = std::cos(reference_data.azimuth);
  }
  else {
    jeod::Vector3::copy(reference_position_unit_pfix,
                  origin_position_unit_pfix);

    /* In PfixReferencePoint::set_direction() (called from
       RangeComputation::set_reference_data()), from 1st line of this
       method, reference_data.direction was:
         - forced to be expressed in planet-fixed frame, and
         - checked for 0 magnitude: if zero magnitude was identified, the
              ref_point_set flag was set to false and this method already
              exited.*/
    jeod::Vector3::copy(reference_data.direction,
                  origin_direction);
    jeod::Vector3::cross( origin_direction,
                    origin_position_unit_pfix,
                    dir_x_pos_unit_pfix);
    jeod::Vector3::normalize( dir_x_pos_unit_pfix);
    /* If origin_direction and origin_position_unit_pfix are parallel (i.e
       origin_direction is topocentric-vertical), the cross product,
       dir_x_pos_unit_pfix, will be the zero-vector; normalization of this
       zero-vector will have no effect, and dir_x_pos_unit_pfix will remain
       a zero-vector.
       When it is used in RangeComputation::update_using_cartesian(), the
       arc-sine of zero will assign zero to the crossrange angle, resulting
       in the downrange angle evaluating to be equal to the total range
       angle.*/
    if (MathUtils::is_near_equal(jeod::Vector3::vmag(dir_x_pos_unit_pfix), 0.0)) {
      message::warn(__FILE__, __LINE__, "Invalid reference direction\n",
        "The reference direction is the topocentric zenith or nadir at the "
        "reference position.\n"
        "\"Downrange\" and \"crossrange\" are undefined.\n"
        "Crossrange angle will always be 0 and downrange angle will always\n"
        "equal the total angle.\n");
    }
  }
}

/*****************************************************************************
update_using_polar
Purpose:(Updates the range using the polar values - longitude, latitude, and a
         direction specified by azimuth)
*****************************************************************************/
void
RangeFromPfixReference::update_using_polar()
{
  // sin and cos of geocentric latitude.
  target_sin_lat = std::sin(state.sphere_coords.latitude);
  target_cos_lat = std::cos(state.sphere_coords.latitude);
  target_longitude = state.sphere_coords.longitude;

  RangeComputation::update_using_polar();
}

/*****************************************************************************
update_using_cartesian
Purpose:(Updates the range using the cartesian values)
*****************************************************************************/
void
RangeFromPfixReference::update_using_cartesian()
{
  jeod::Vector3::scale(state.cart_coords,
                 (1/current_radius),
                 target_position_unit_pfix);

  RangeComputation::update_using_cartesian();
}

} // namespace cml
