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
   (Specific implementations of the WatchValuesBase base-class; these have
    JEOD dependencies.)

PYTHON_MODULE: (cml)

PROGRAMMERS:
   (((Gary Turner) (OSR) (August 2017) (Antares))
 ******************************************************************************/

#ifndef CML_WATCH_VALUES_SPECIFIC__JEOD_HH
#define CML_WATCH_VALUES_SPECIFIC__JEOD_HH

#include <cstddef>
#include <list>
#include <utility>
#include "watch_values_base.hh"
#include "jeod/models/environment/gravity/include/spherical_harmonics_gravity_controls.hh"

namespace cml {

/*****************************************************************************
WatchValuesGravityAdjust
Purpose:(Modifies the degree and order of a specified gravitational field)
NOTE: use of this->
*****************************************************************************/
template <typename varT>
class WatchValuesGravityAdjust : public WatchValuesBase<varT> {
 protected:
  jeod::SphericalHarmonicsGravityControls & grav_controls; /* (--)
       reference to the JEOD gravity controls being managed by this event.*/
  std::list< std::pair< varT, unsigned int> > grav_fidelity_list{}; /* (--)
       A list of paired triggers and targets.  Triggers are type varT template
       and might be, e.g., radial distance.  Targets are the values to which
       the spherical harmonics degree and order will be assigned; this event
       execution will assign degree = order.  For spherical gravity, use 0.*/
 public:
  explicit WatchValuesGravityAdjust( jeod::SphericalHarmonicsGravityControls & grav_controls_)
    :
    WatchValuesBase<varT>(),
    grav_controls(grav_controls_)
  {
    // Make this class type default to being multi-shot.  This means that when
    // a crossing is detected, the event will not deactivate.  This behavior is
    // desirable in general because we have a list of events to process.
    // Shift the deactivation to be associated with the speecific-execution
    // method when the list of events has run out.
    this->multi_shot = true;
  }
  WatchValuesGravityAdjust ( const WatchValuesGravityAdjust& rhs) = delete;
  WatchValuesGravityAdjust & operator = (
                                const WatchValuesGravityAdjust& rhs) = delete;
  /***************************************************************************
  load_data populates grav_fidelity_list
  ***************************************************************************/
  void load_data( size_t size,
                  varT * thresholds,
                  unsigned int * deg_order)
  {
    for (size_t ii = 0; ii < size; ++ii) {
      grav_fidelity_list.emplace_back(thresholds[ii], deg_order[ii]);
    }
  }
 protected:
  /***************************************************************************
  specific_execution runs
  ***************************************************************************/
  virtual bool specific_execution()
  {
     const auto degree_order = grav_fidelity_list.front().second;
     grav_controls.degree = degree_order;
     grav_controls.order  = degree_order;
     grav_controls.spherical = (degree_order == 0);
     grav_fidelity_list.pop_front();

     // If that is the last setting, can stop watching.
     if (grav_fidelity_list.empty()) {
        this->active = false;
     }
     else {
        // Keep watch active, reset the reference value for the next scheduled
        // change
        this->reference = grav_fidelity_list.front().first;
     }
     return false;
  }
};

} // namespace cml

#endif
