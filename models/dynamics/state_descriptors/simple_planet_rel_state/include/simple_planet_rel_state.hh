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

LIBRARY DEPENDENCY:
   ((../src/simple_planet_rel_state.cc))

PYTHON_MODULE: (cml)

PROGRAMMERS:
  (((Gary Turner) (OSR) (Apr 2017) (Antares) (first cut)))
**********************************************************************/

#ifndef CML_SIMPLE_PLANET_REL_STATE_HH
#define CML_SIMPLE_PLANET_REL_STATE_HH

#include <string>
#include "jeod/models/dynamics/derived_state/include/relative_derived_state.hh"
#include "cml/models/utilities/subscriptions/include/subscriptions.hh"
#include "jeod/models/dynamics/dyn_body/include/dyn_body.hh"
#include "jeod/models/dynamics/dyn_manager/include/class_declarations.hh"

namespace cml {

class SimplePlanetRelState : public SubscriptionBase,
                             public jeod::RelativeDerivedState
{
 protected:
  std::string body_frame_name; /* (--)
         name of the body-frame, not including the name of the body.
         E.g. "composite_body", "structure", etc.*/
  std::string planet_frame_name; /* (--)
         name of the planet reference frame, including the name of the planet
         E.g. Earth.inertial, Moon.pfix. */
 public:
  double reference_radius{0.0}; /* (m) Reference-radius for computing the altitude*/
  double altitude{0.0};         /* (m) height of the frame-of-interest above the
                                  reference-height. */

  SimplePlanetRelState(std::string  body_frame_name_,
                       std::string  planet_frame_name_);
  SimplePlanetRelState (const SimplePlanetRelState&) = delete;
  SimplePlanetRelState & operator = (const SimplePlanetRelState&) = delete;

  void initialize(jeod::DynBody & subject_body,
                          jeod::DynManager & dyn_manager) override;
  void update() override;
};

} // namespace cml

#endif
