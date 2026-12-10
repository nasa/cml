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
PURPOSE: (Definition of the bodies in the wake profile.)

LIBRARY DEPENDENCY:
   ((../src/wake_bodies.cc))

PYTHON_MODULE: (cml)

PROGRAMMERS:
  ( ((Gary Turner) (OSR) (Mar 2016) (Antares)
                (New adaptation to meet Antares coding standards))
    ((Bingquan Wang) (OSR) (Oct 2016) (Antares)
                (Library dependency warning fixing)))
**********************************************************************/
#ifndef CML_WAKE_PARAMS_HH
#define CML_WAKE_PARAMS_HH

namespace cml {

/*****************************************************************************
WakeParamsSub
Purpose:(A set of distance thresholds for the rev-flow and PRF models)
*****************************************************************************/
class WakeParamsSub
{
 public:
  double  start_dist{0.0}; /* (m)
       Separation distance between bodies where sub-model starts */
  double  stop_dist{0.0};  /* (m)
       Separation distance between bodies where sub-model stops  */
  double  radial_dist{0.0};  /* (m)
       Radial separation distance between bodies where sub-model stops */

  WakeParamsSub() = default;
};

/*****************************************************************************
WakeParams
Purpose:(Replaces the struct PARAM.
         Provides the controlling parameters for the model.)
*****************************************************************************/
class WakeParams
{
 public:
  bool generate_distance_override{false}; /* (--)
       If there is no force, no reverse flow and no PRF to compute, the model
       will immediately return by default, with no computations.  This flag
       forces the computation of the separation, trailing and radial distances
       even when they are not going to be used for the conventional outputs.*/
  double grid_origin[3]{}; /* (m)
       Vector from bodyA struc origin to grid_origin. In bodyA struc frame.*/
  double  mach_off{0.0}; /* (--)
       Mach number below which to switch off the wake model */
  double main_body_diameter{0.0}; /* (m)
       Reference diameter of the wake-generating body.*/
  WakeParamsSub rev_flow; /* (--) params for rev-flow model */
  WakeParamsSub prf;      /* (--) params for prf model */

  WakeParams() = default;
};

} // namespace cml

#endif
