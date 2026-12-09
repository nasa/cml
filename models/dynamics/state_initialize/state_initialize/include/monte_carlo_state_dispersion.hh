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
PURPOSE: (Disperses the state directly.  Allows the application of dispersions
          specified in one coordinate system with nominal state values specified
          in another.
          Supports translational state dispersion only;
          addition of rotational state dispersion is simple.)


LIBRARY DEPENDENCY:
    ((../src/monte_carlo_state_dispersion.cc))

PYTHON_MODULE: (cml)

PROGRAMMERS:
    (((Gary Turner) (OSR) (Jan 2019) (Antares) (initial)))
    )
******************************************************************************/

#ifndef CML_MONTE_CARLO_STATE_DISPERSION_HH
#define CML_MONTE_CARLO_STATE_DISPERSION_HH

#include "jeod/models/dynamics/body_action/include/dyn_body_init_trans_state.hh"

namespace cml {

class MonteCarloStateDispersion {
 protected: // external reference
  jeod::DynBodyInitTransState & trans_init; /* (--) reference to StateInitialize's
                                                    DynBodyInitTransState instance.*/

 public:
  enum DispersionFrame{
    Inertial = 0, /* Dispersion is in Inertial   */
    Lvlh     = 1, /* Dispersion is in LVLH */
    UVW      = 2, /* Dispersion is in UVW */
  };

  DispersionFrame frame{Inertial}; /* (--) specifies the frame in which the
                                 position-velocity dispersion values are to be
                                 interpreted.*/
  bool disperse_pv{false};      /* (--) Flag indicating whether to apply dispersions.*/
  double position_dispersion[3]{}; /* (m) Input values by which the initial
                                        position vector is to be dispersed */
  double velocity_dispersion[3]{}; /* (m/s) Input values by which the initial
                                        velocity vector is to be dispersed */


 protected: // working variables
  double position_dispersion_inertial[3]{}; /* (m) position_dispersion values
                                                 transformed to inertial
                                                 reference frame.*/
  double velocity_dispersion_inertial[3]{}; /* (m/s) velocity_dispersion values
                                                 transformed to inertial
                                                 reference frame.*/

 public:
  explicit MonteCarloStateDispersion(jeod::DynBodyInitTransState & trans_init_in);
  virtual ~MonteCarloStateDispersion() = default;
  MonteCarloStateDispersion (const MonteCarloStateDispersion&) = delete;
  MonteCarloStateDispersion & operator = (const MonteCarloStateDispersion&) = delete;

  void disperse_trans_state();
};

} // namespace cml

#endif
