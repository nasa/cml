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
PURPOSE: (Manages the desired fidelity of the gravity model for one
          particular vehicle and one particular planetary body.)

PROGRAMMERS:
  (((Gary Turner) (OSR) (August 2019) (Antares) (initial))
   ((Daniel Ghan) (OSR) (April 2020) (Antares) (Made the table internal)))
**********************************************************************/

#include "cml/models/utilities/subscriptions/include/subscriptions.hh"
#include "cml/models/utilities/table_interp_cpp/include/table_independent_variable.hh"
#include "jeod/models/environment/gravity/include/spherical_harmonics_gravity_controls.hh"
#include "jeod/models/utils/math/include/vector3.hh"
#include "jeod/models/utils/ref_frames/include/ref_frame.hh"

#include "../include/gravity_fidelity_manager.hh"

#include <cmath>

namespace cml {

/*****************************************************************************
Constructor
*****************************************************************************/
GravityFidelityManager::GravityFidelityManager(
    jeod::SphericalHarmonicsGravityControls & grav_controls_,
    const jeod::RefFrame                    & source_frame_,
    const jeod::RefFrame                    & target_frame_)
  :
  grav_controls(grav_controls_),
  source_frame(source_frame_),
  target_frame(target_frame_)
{
  // There are no versions of this model that do not use the table lookup, so
  // go ahead and subscribe it now.
  table.subscribe();
}

/*****************************************************************************
initialize
Purpose:(initializes the model and its dependencies)
*****************************************************************************/
void
GravityFidelityManager::initialize()
{
  table.load_independent_data( distance,
                               distance_data,
                               TableIndependentVariable::Prev);
  table.load_dependent_data( degree_order,
                             deg_ord_data);
  table.initialize();
  SubscriptionBase::initialize();
}

/*****************************************************************************
update
Purpose:(Main execution)
*****************************************************************************/
void
GravityFidelityManager::update()
{
  if (!active) {
    return;
  }

  double position[3];
  target_frame.compute_position_from( source_frame, position);
  distance = jeod::Vector3::vmag(position);

  table.update();

  // The simple-table-lookup generic capability uses double as the default
  // data type.  Therefore, even though degree and order are unsigned int
  // types, they must be stored as double.
  const auto new_degree_order = static_cast<unsigned int>(std::lround(degree_order));
  grav_controls.spherical = new_degree_order == 0;
  grav_controls.set_degree_order(new_degree_order, new_degree_order);
}

} // namespace cml
