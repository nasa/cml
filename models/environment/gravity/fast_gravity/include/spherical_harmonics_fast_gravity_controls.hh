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

Purpose:
  (Provides a predictive capability to SphericalHarmnicsGravityControls without needing to
  recompute the full spherical harmonics)

Library dependencies:
  ((../src/spherical_harmonics_fast_gravity_controls.cc))

PYTHON_MODULE: (cml)

Programmers:
 (((Gary Turner) (OSR) (May 2014) (Antares) (Implementation of Blair Thompson's
                               algorithm originally written for earlier JEOD))
  ((Bingquan Wang) (OSR) (June 2017) (Antares) (Code cleanup for IV&V))
 )

*******************************************************************************/

#ifndef CML_SPHERICAL_HARMONICS_FAST_GRAVITY_CONTROLS_HH
#define CML_SPHERICAL_HARMONICS_FAST_GRAVITY_CONTROLS_HH

#include "jeod/models/dynamics/dyn_manager/include/base_dyn_manager.hh"
#include "jeod/models/environment/gravity/include/gravity_integ_frame.hh"
#include "jeod/models/environment/gravity/include/spherical_harmonics_gravity_controls.hh"

namespace cml {

class SphericalHarmonicsFastGravityControls : public jeod::SphericalHarmonicsGravityControls {

// Member data

 public:
   bool fast_enabled{true}; /* (--) Model level flag. Use regular SphHarmGravCon if not. */

   unsigned int count_limit{10}; /* (--)
        The maximum number of fast gravity computations before regular
        computation is used again.*/

   bool compute_count_limit{true}; /* (--)
        Base the value of count_limit automatically on the threshold value
        (below).  Otherwise, it is a user-settable value.*/

   double threshold_ratio_delta_acc{1.0E-7}; /* (--)
        The target ratio between the magnitudes of the (difference between
        the fast and regular grav accel vectors) and the (regular grav
        accel vector).  Used only if compute_count_limit. */

 private:
   bool available{false}; /* (--)
        Internal flag, set off if tolerance exceeded
        and on with each full computation.*/

   bool first_pass{true}; /* (--)
        Internal flag, set for the first pass through the algorithm.
        Prevents the count_limit getting reset because the comparison will
        be far out of tolerance on the first pass.*/

   unsigned int count{0}; /* (--) count since last full computation */

   double reference_pos_pfix[3]{}; /* (m)  position at last computation */

   double delta_pos[3]{}; /* (m) position change since last computation */

   double reference_accel_pfix[3]{}; /* (m/s2)  acceleration at last computation */

   double reference_gradient_pfix[3][3]{}; /* (1/s2)
       gravity gradient at last computation expressed in pfix reference frame.*/

   double reference_gradient_inrtl[3][3]{}; /* (1/s2)
       gravity gradient at last computation expressed in inrtl ref frame.*/

   double reference_potential{0.0}; /* (J/kg) grav potential at last computation */


//Methods

 public:
   SphericalHarmonicsFastGravityControls() = default;
   ~SphericalHarmonicsFastGravityControls() override = default;

   SphericalHarmonicsFastGravityControls (
      const SphericalHarmonicsFastGravityControls &) = delete;

   SphericalHarmonicsFastGravityControls & operator= (
      const SphericalHarmonicsFastGravityControls &) = delete;

   void initialize_control ( jeod::GravityManager &grav_manager_in) override;

   void  calc_nonspherical ( const double integ_pos[3], // In: unused
                                     const double inertial_position[3], // In: M Point of interest, inrtl frm
                                     const jeod::GravityIntegFrame & grav_source_frame, // In: Unused
                                     double body_grav_accel[3], // Out: M/s2 Accel for given grav body
                                     double dgdx[3][3],         // Out: 1/s2 Gradient for given grav body
                                     double & pot) override;    // Out: --   Potential

   void reset_count_limit() {
     if (compute_count_limit) {
       count_limit = 1;
     }
   }
};

} // namespace cml

#endif
