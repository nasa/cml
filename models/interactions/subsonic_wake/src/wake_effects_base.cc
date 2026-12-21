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
PURPOSE: (A generic model to simulate the common elements of the
          reverse-flow and pressure-recovery fraction (PRF) of the wake.)

REFERENCE:
   ((Derived from Orion Subsonic wake model for Orion by Mark McPherson)
    (CM Wake Recirculation Zone CFD Report - EG-CAP-10-134 (11/3/2010))
    (Orion Sim Data Book (06/06/2011) - Reference drag area (Cd*S_ref) for FBC))

PROGRAMMERS:
  (((Mark McPherson) (NASA/DM42) (Apr 2012) (ANTARES) (Foundation))
   ((Gary Turner) (OSR) (Mar 2016) (Antares)
                (New adaptation to meet Antares coding standards)))

NOTES:
     Body A - The wake-producing body
     Body B - The object inside the wake
**********************************************************************/

#include <cmath>
#include "../include/wake_bodies.hh"
#include "../include/wake_effects.hh"
#include "../include/wake_params.hh"
#include "jeod/models/utils/math/include/vector3.hh"

namespace cml {

/*****************************************************************************
constructor
*****************************************************************************/
WakeEffectsBase::WakeEffectsBase(
     const WakeGeneratingBody & objectA_in,
     const WakeFollowingBody & objectB_in,
     const WakeParamsSub & params_in)
   :
   objectA(objectA_in),
   objectB(objectB_in),
   params(params_in)
{
  subscribe_name = "WakeEffectsBase:";
}

/*****************************************************************************
generate_trail_and_radial_dist
Purpose:(Calculates offset_trail_dist and offset_radial_dist)
*****************************************************************************/
void
WakeEffectsBase::generate_trail_and_radial_dist()
{
  // trailing distance - offset * cos (pi - total_alpha)
  // offset_trail_dist = objectB.trailing_distance +
  //                     grid_offset * std::cos( objectA.total_alpha);
  // NOTE:
  //  There is a fundamental diference between trailing_distance and
  //    radial_distance.  See documentation section 3.3 "Query Model
  //    Boundaries" for more discussion on this topic.
  //  trailing_distance is more like a displacement, it can be
  //    computed to have a negative sign so it is valid to add the
  //    displacement (offset * cos(alpha)) to it.
  //  radial_distance is a scalar distance.  it is not valid to add (or
  //    subtract) the displacement (offset * sin(alpha)) to a scalar distance
  //    because we do not know whether the addition will extend the existing
  //    distance or reduce it -- and even carry it back through 0 and out on
  //    the other side.
  //  Instead, we must recompute the radial distance.  We do know the vector
  //    from the original grid point to objectB, expressed in objectA's
  //    body-frame.  The equivalent offset vector requires subtracting the
  //    grid-offset on the x-axis of the body-frame.
  //        vec s' = vec s - [offset, 0,0]
  double pos_wrt_offset_grid_in_bodyA[3];
  jeod::Vector3::copy(objectB.pos_wrt_grid_in_bodyA,
                pos_wrt_offset_grid_in_bodyA);
  pos_wrt_offset_grid_in_bodyA[0] -= grid_offset;

  // Now we can obtain the offset_trail_distance and offset radial_distance
  // without resorting to trig functions:
  const double offset_sep_dist = jeod::Vector3::vmag( pos_wrt_offset_grid_in_bodyA);
  offset_trail_dist = -jeod::Vector3::dot(  pos_wrt_offset_grid_in_bodyA,
                                      objectA.unitvec_freestream);
  offset_radial_dist = std::sqrt( (offset_sep_dist * offset_sep_dist) -
                                  (offset_trail_dist * offset_trail_dist));

  in_region = ((offset_trail_dist >  params.start_dist) &&
               (offset_trail_dist <= params.stop_dist) &&
               (offset_radial_dist < params.radial_dist));
  force_toward_A = 0.0;
}

} // namespace cml
