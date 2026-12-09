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
PURPOSE: (A really simple extension of relative derived state. 
          Separation state is for two dyn-bodies, something else was needed
          for planet->body state.)

PROGRAMMERS:
  (((Gary Turner) (OSR) (Apr 2017) (Antares) (first cut)))
**********************************************************************/

#include <string>
#include <utility>

#include "../include/simple_planet_rel_state.hh"
#include "cml/models/utilities/subscriptions/include/subscriptions.hh"
#include "jeod/models/dynamics/derived_state/include/relative_derived_state.hh"
#include "jeod/models/dynamics/dyn_body/include/dyn_body.hh"
#include "jeod/models/dynamics/dyn_manager/include/class_declarations.hh"
#include "jeod/models/utils/math/include/vector3.hh"

namespace cml {

/*****************************************************************************
Constructor
*****************************************************************************/
SimplePlanetRelState::SimplePlanetRelState(
     std::string body_frame_name_,
     std::string planet_frame_name_)
  :
  body_frame_name(std::move(body_frame_name_)),
  planet_frame_name(std::move(planet_frame_name_))
{
  subscribe_name = "SimplePlanetRelState:";

  direction_sense = jeod::RelativeDerivedState::ComputeSubjectStateinTarget;
}

/*****************************************************************************
initialize
Purpose:(initializes the model)
*****************************************************************************/
void
SimplePlanetRelState::initialize(
   jeod::DynBody & subject_body,
   jeod::DynManager & dyn_manager)
{
  if (!enabled) {
    return;
  }
  // Set subject-frame-name and target-frame-name temporarily for the
  // RelDerState initialization.
  subject_frame_name = body_frame_name;
  target_frame_name = planet_frame_name;
  jeod::RelativeDerivedState::initialize( subject_body, dyn_manager);

  SubscriptionBase::initialize();
}


/*****************************************************************************
update
Purpose:(Computes the state)
*****************************************************************************/
void
SimplePlanetRelState::update()
{
  if (!SubscriptionBase::active) {
    return;
  }

  jeod::RelativeDerivedState::update();
  altitude = jeod::Vector3::vmag(rel_state.trans.position) - reference_radius;
}

} // namespace cml
