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
   (Defines the planet-fixed reference-point for computations of range.)

Library Dependency:
   ((../src/pfix_reference_point.cc))

PYTHON_MODULE: (cml)

Programmers:
   (((Gary Turner)    (OSR)        (Sept 2014)  (Initial version))
    ((Debbie Merritt) (NASA)       (Nov 2014)   (Added units definition to reference parameters))
    ((Dan Jordan)     (Jacobs/JETS) (June 2017) (EM1 V&V cleanup)))
*******************************************************************************/

#ifndef CML_PFIX_REFERENCE_POINT_HH
#define CML_PFIX_REFERENCE_POINT_HH

#include "jeod/models/utils/planet_fixed/planet_fixed_posn/include/planet_fixed_posn.hh"

namespace cml {

class PfixReferencePoint : public jeod::PlanetFixedPosition
{
 public:
  enum PositionType {
    undefined,
    topodetic,
    topocentric,
    inertial,
    pfix
  };

  // INPUT
  PositionType position_type{undefined};   /* (--)  enumeration for specifying position*/
  PositionType direction_type{undefined};  /* (--)  enumeration for specifying direction*/

  double latitude{0.0};  /* (rad)
     Latitude of ref point. Distinction between topocentric and topodetic
     is provided by selection of "position_type". */
  double longitude{0.0}; /* (rad)
     Longitude of ref point. Distinction between topocentric and topodetic
     is provided by selection of "position_type". */
  double altitude{0.0};  /* (m)
     Altitude of ref point. Distinction between topocentric and topodetic
     is provided by selection of "position_type". */


  double position[3]{}; /* (m)
     Cartesian position vector. Distinction between inertial and
     planet-fixed is provided by selection of "position_type". */

  double azimuth{0.0}; /* (rad)
       Azimuth for specifying direction, measured from North towards East.
       Use of azimuth requires setting direction_type to be either
       topocentric or topodetic, but topocentric and topodetic azimuths
       are equivalent so either is sufficient.*/
  double direction[3]{}; /* (--)
       Cartesian vector specifying direction, not necessarily a unit vector.
       Use of this vector to specify direction requires setting
       direction_type to be either inertial or pfix.  Selection of which
       identifies how the values in the vector should be interpreted. */

  PfixReferencePoint() = default;
  ~PfixReferencePoint() override = default;
  PfixReferencePoint(const PfixReferencePoint& rhs) = delete;
  PfixReferencePoint & operator = (const PfixReferencePoint&) = delete;

  void set_point (double & reference_radius, bool & ref_point_set);
  void set_direction (bool & use_polar_direction, bool & ref_point_set);
};

} // namespace cml

#endif
