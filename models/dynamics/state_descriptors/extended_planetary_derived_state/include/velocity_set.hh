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
   (The velocity-set provides data and methods for generating velocity,
    azimuth, flight-path angle, and altitude rate for a given velocity.
    The two intended velocities are inertially- and ECEF- referenced.
    The altitude rates between these two are very close, but not identical.

ASSUMPTIONS AND LIMITATIONS
   ((The velocity is intended to be expressed in the inertial reference frame.)
    (The model expects a reference to a transformation matrix from inertial to
      the reference frame in which the results will be expressed.
      The output reference frame will typically be topocentric or topodetic.)
    (The orientation of the output frame is not computed in this model;
      it is expected that it will be computed externally, and this model
      will access it via the transformation matrix reference.)
   )

LIBRARY DEPENDENCIES:
   ((../src/velocity_set.cc))

PYTHON_MODULE: (cml)

PROGRAMMERS:
   (((Gary Turner) (OSR) (February 2015)
                      (New implementation of PlanetaryDerivedState for Antares)))
 ******************************************************************************/

#ifndef CML_VELOCITY_SET_HH
#define CML_VELOCITY_SET_HH

namespace cml {

/*****************************************************************************
VelocitySet
Purpose:(Collection of velocity elements for topocentric and topodetic frame
         representations of the inertial and relative velocities.)
*****************************************************************************/
class VelocitySet{
 public:
  double velocity[3]{};   /* (m/s) 3-vector velocity in arbitrary frame */
  double vel_xy{0.0};        /* (m/s) x-y-plane component of velocity */
  double flight_path{0.0};   /* (rad) flight-path angle */
  double azimuth{0.0};       /* (rad) azimuth */
  double altitude_rate{0.0}; /* (m/s) Altitude rate */
 protected:
  bool initialized{false};     /* (--) Indicates that all necessary inputs are set */
  const double (&T_inrtl_to_this)[3][3]; /* (--)
            reference to the inertial-to-topo* (NED) transformation matrix.
            This is computed in TopoContainer::update() */
  const double * inrtl_velocity{nullptr};         /* (m/s)
            pointer to either the relative- or inertial- velocity 3-vector */

 public:
  explicit VelocitySet(const double (&T_inrtl_this_in)[3][3]);
  VelocitySet (const VelocitySet & rhs) = delete;
  VelocitySet & operator = (const VelocitySet & rhs) = delete;
  void initialize(const double * vel_in);
  void update();
};

} // namespace cml

#endif
