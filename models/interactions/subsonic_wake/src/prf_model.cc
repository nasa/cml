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
PURPOSE: (A generic model to simulate the pressure-recovery fraction (PRF)
          of the wake.)

REFERENCE:
   ((Derived from Orion Subsonic wake model for Orion by Mark McPherson)
    (CM Wake Recirculation Zone CFD Report - EG-CAP-10-134 (11/3/2010))
    (Orion Sim Data Book (06/06/2011) - Reference drag area (Cd*S_ref) for FBC))

PROGRAMMERS:
  (((Mark McPherson) (NASA/DM42) (Apr 2012) (ANTARES) (Foundation))
   ((Gary Turner) (OSR) (Mar 2016) (Antares)
                (New adaptation to meet Antares coding standards))
   ((Daniel Ghan) (OSR) (Jun 2020) (Antares) (Simplified user interface)))

NOTES:
     Body A - The wake-producing body
     Body B - The object inside the wake
**********************************************************************/

#include <cmath>
#include <cstddef>
#include <vector>
#include "../include/wake_bodies.hh"
#include "../include/wake_effects.hh"
#include "../include/wake_params.hh"

namespace cml {

/*****************************************************************************
constructor
*****************************************************************************/
WakePrfModel::WakePrfModel(
     const WakeGeneratingBody & objectA_in,
     const WakeFollowingBody & objectB_in,
     const WakeParams & params_in)
   :
   WakeEffectsBase( objectA_in,
                    objectB_in,
                    params_in.prf),
   main_body_diameter(params_in.main_body_diameter),
   indep_mach( "mach", objectA.freestream_mach),
   indep_alpha( "alpha", objectA.total_alpha),
   indep_trail_diam( "trail diam", trail_diameters),
   indep_eff_diam( "effective diam", effective_diam),
   prf_lookup( PRF_mean)
{}

/*****************************************************************************
initialize
Purpose:(initializes the lookup table)
*****************************************************************************/
void
WakePrfModel::initialize()
{
  if (!enabled || !data_loaded) {
    return;
  }

  // Load independent data
  indep_mach.load_data(mach_axis);
  indep_alpha.load_data(alpha_axis);
  indep_trail_diam.load_data(trail_diam_axis);
  indep_eff_diam.load_data(effective_diam_axis);

  // Load dependent data
  const std::vector<size_t> dim_list {
    1,
    mach_axis.size(),
    alpha_axis.size(),
    trail_diam_axis.size(),
    effective_diam_axis.size()
  };
  prf_lookup.load_data(prf_table, dim_list);

  // Link it all together
  table_set.add_table(prf_lookup);
  table_set.add_independent_variable( indep_mach);
  table_set.associate_table_and_independent();
  table_set.add_independent_variable( indep_alpha);
  table_set.associate_table_and_independent();
  table_set.add_independent_variable( indep_trail_diam);
  table_set.associate_table_and_independent();
  table_set.add_independent_variable( indep_eff_diam);
  table_set.associate_table_and_independent();

  table_set.initialize();
  if (table_set.is_initialized()) {
    // WakeEffectsBase::initialize doesn't exist, but it could in the future.
    // In the meantime, this will call SubscriptionBase::initialize().
    WakeEffectsBase::initialize();
    table_set.subscribe();
  }
}

/*****************************************************************************
update
Purpose:(Updates the model)
*****************************************************************************/
void
WakePrfModel::update()
{
  if (!active) {
    return;
  }

  generate_trail_and_radial_dist(); // and "in_region" flag.
                                    // In WakeEffectsBase

  trail_diameters = offset_trail_dist / main_body_diameter;
  // Calculate the reference diameter for B, in the wake */
  effective_diam = std::sqrt( 4 * effective_area_sf * objectB.get_area() / M_PI );

  if (in_region) {
    table_set.update();
    //PRF = PRF_mean + unc_factor * (1.0 - PRF_mean) * 0.4;
    PRF = PRF_mean + unc_factor * (1.0 - PRF_mean) * 0.4;


    if (objectB.get_generate_force()) {

      // NOTE - looks like RevFlow version but different constant and sign
      //        difference on axial_sep_vel, so keep independent.

      // FIXME Turner 2021/04
      //       PRF can be negative, and this uses the sqrt of PRF
      // eff_wake_vel = objectA.freestream_vel_mag * sqrt( PRF ) -
      //                objectB.axial_sep_vel;
      //       Going to try rearranging to apply PRF to dynamic-pressure
      //       instead, effectively modifying both the freestream
      //       velocity and separation velocity.
      eff_wake_vel = objectA.freestream_vel_mag - objectB.axial_sep_vel;
      force_toward_A = 0.5 * PRF * objectA.freestream_density *
                   eff_wake_vel * eff_wake_vel * objectB.get_drag_area();
      if (eff_wake_vel > 0) {
        force_toward_A *= -1;
      }
    }
  }
  else { // not in region.
    PRF = 1.0;
  }
}

/*****************************************************************************
deactivate
Purpose:(deactivates the model)
*****************************************************************************/
void
WakePrfModel::deactivate()
{
  PRF = 1.0;
  force_toward_A = 0;
  WakeEffectsBase::deactivate();
}

} // namespace cml
