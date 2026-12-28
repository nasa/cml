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
  (Spherical interpolation algorithm for handling quaternion interpolation.)

LIBRARY DEPENDENCY:
    ((../src/quaternion_spherical_interpolator.cc)
    )

PYTHON_MODULE: (cml)

PROGRAMMERS:
  (((Gary Turner) (OSR) (November 2017) (New implementation))
  )
*******************************************************************************/
#ifndef CML_QUATERNION_SPHERICAL_INTERPOLATOR_HH
#define CML_QUATERNION_SPHERICAL_INTERPOLATOR_HH

#include "jeod/models/utils/quaternion/include/quat.hh"

namespace cml {

// NOTE - this does not attempt to get any values or put any values anywhere.
//        It is the responsibility of the table to populate and extract data
//        from this class because the table class knows where the
//        interpolation data is located and where the interpolated values
//        need to go.

class QuaternionSphericalInterpolator
{
 public:
  // input
  bool use_spherical_interp{true}; /* (--)
       Flag indicating that the interpolation will be attempted using the
       spherical interpolation algorithm.  Default True.*/
  jeod::Quaternion quat_0; /* (--)
        quaternion at one end of interpolation domain.*/
  jeod::Quaternion quat_1; /* (--)
        quaternion at other end of interpolation domain.*/
  double frac{0.0}; /* (--) fraction of cell from quat_0 to quat_1.*/

  // output
  jeod::Quaternion quat_out; /* (--) interpolated quaternion.*/

 protected:
  double epsilon_interp{1.0E-15}; /* (--)
          small value used to determine whether to perform the trig function
          aspects of the spherical-interpolation for the quaternion
          determination.  Avoids the computation if within this
          fraction of either end of the interpolation domain.*/
  double epsilon_delta{1.0E-15}; /* (--)
          small value used to determine whether to perform the trig function
          aspects of the spherical-interpolation for the quaternion
          determination.  Avoids the computation if the scalar component of
          the combined quaternion is within this value of 1 ... which occurs
          if the two quaternions on either end of the interval are almost
          identical. */

 public:
  QuaternionSphericalInterpolator() = default;
  virtual ~QuaternionSphericalInterpolator() = default;
  QuaternionSphericalInterpolator (const QuaternionSphericalInterpolator&) = delete;
  QuaternionSphericalInterpolator& operator = (
                                    const QuaternionSphericalInterpolator&) = delete;

  void update();
  void set_epsilon_interp( double new_epsilon);
  void set_epsilon_delta( double new_epsilon);
};

} // namespace cml

#endif
