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
  (Simulates the effects of RCS thruster build-up and trail-off.)

LIBRARY DEPENDENCY:
  ((../src/rcs_build_trail.cc))

PYTHON_MODULE: (cml)

PROGRAMMERS:
  (((Michael McCarthy) (OSR) (Jul 2019) (ANTARES) (CM RCS Refactor, removed C
                             interfacing, split scale factors model into
                             sub-models))
   ((Daniel Ghan)      (OSR) (Mar 2020) (ANTARES) (Added Scale Factor
                             Interface, split CML model from CEV model)))
******************************************************************************/

#ifndef CML_RCS_BUILD_TRAIL_HH
#define CML_RCS_BUILD_TRAIL_HH

#include "rcs_scale_factor_interface.hh"

namespace cml {

/*****************************************************************************
RcsBuildUpTrailOffJetData
Purpose:(Jet-specific data for RcsBuildUpTrailOff)
*****************************************************************************/
class RcsBuildUpTrailOffJetData
{
 public:
  double rise_time{0.0}; /* (s) Rise time */
  double decay_time{0.0}; /* (s) Decay time */
  double decay_time_abort{0.0}; /* (s) Decay time when post LAS abort */
  double tf_build_up{1.0}; /* (--) Thrust factor from the build-up model */
  double tf_trail_off{1.0}; /* (--) Thrust factor from the trail-off model */

  RcsBuildUpTrailOffJetData() = default;
};

/*****************************************************************************
RcsBuildUpTrailOff
Purpose:(Models RCS jets' build-up to full thrust and trail-off to zero thrust)
*****************************************************************************/
class RcsBuildUpTrailOff
{
 protected:
  RcsScaleFactorInterface& interface; /* (--) Structure for passing data to and
                                              from other scale factor models */
  RcsBuildUpTrailOffJetData* jet; /* (--) Pointer to array of per-jet data
                                          structures */
  const double & current_time; /* (s) Current time */

 public:
  bool   active{false}; /* (--) Flag to enable the build-up/trail-off model */

  RcsBuildUpTrailOff( RcsScaleFactorInterface& interface_,
                      RcsBuildUpTrailOffJetData * const jet_,
                      const double& time);
  RcsBuildUpTrailOff & operator = ( const RcsBuildUpTrailOff &) = delete;
  RcsBuildUpTrailOff( const RcsBuildUpTrailOff &) = delete;
  virtual ~RcsBuildUpTrailOff() = default;
  virtual void build_up_trail_off_effects();
};

} // namespace cml

#endif
