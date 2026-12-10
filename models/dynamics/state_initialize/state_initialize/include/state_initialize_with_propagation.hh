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
PURPOSE: (Allows the specification of a known state at a time other than the
          desired simulation-initialization-time.  This state can be propagated
          to the desired simulation-start-time and then used to initialize the
          simulation.)

ASSUMPTIONS AND LIMITATIONS:
   (( Initial propagation assumes that the primary gravity-body rotates on
      its z-axis, and that 3rd-bodies are static for the duration of the
      "make-up" integration.  Once the sim starts in full, the integration
      will be conducted using normal procedures.
     )
   ( Where possible, the simulation should just be run normally for the
     desired propagation time; any sim may be run in reverse if so desired by
     setting the time-model's scale-factor to a negative value.
     This model is provided for more simulations that are complicated with the
     presence of models that have one or more of the following problems:
     - implicit assumptions about start-time being zero,
     - implicit assumptions about the direction of time,
     - are cued off the simulation-counter rather than the dynamic-time
     - an initialization method that depends on initial state and no method
       to re-initialize when the initial state is truly known
     - an initialization method that relies on some pre-defined configuration,
       defined at the intended simulation start time but which is inconsistent
       with the configuration at the known-state's-time; this is only an issue
       in cases where the wrong configuration will interfere with the
       integration from the known-state's-time to the
       intended-simulation-start-time
     - any sort of sensor-effector feedback mechanism that will be invalidated
       by the integration; this is usually only applicable where it is
       necessary to integrate backward in time.
   )

LIBRARY DEPENDENCIES:
   ((../src/state_initialize_with_propagation.cc)
   )

PYTHON_MODULE: (cml)

PROGRAMMERS:
   (((Gary Turner) (OSR) (October 2016) (New))
 ******************************************************************************/

#ifndef CML_STATE_INITIALIZE_WITH_PROPAGATION_HH
#define CML_STATE_INITIALIZE_WITH_PROPAGATION_HH

#include "jeod/models/dynamics/dyn_manager/include/dyn_manager.hh"
#include "jeod/models/dynamics/dyn_body/include/dyn_body.hh"
#include "jeod/models/environment/gravity/include/gravity_manager.hh"

#include "state_initialize.hh"

namespace cml {

class StateInitializeWithPropagation : public StateInitialize
{
 protected:
  jeod::GravityManager & gravity_manager; /* (--)
       Reference to the gravity-model used during the propagation. */
  jeod::DynBody * body{nullptr}; /* (--)
       Internally-set pointer to the jeod::DynBody identified by the
       inherited variable "subject" (inherited from jeod::BodyAction). */

  double T_initial_to_current[3][3]{{1.0, 0.0, 0.0},{0.0, 1.0, 0.0},{0.0, 0.0, 1.0}};      /* (--)
       Direct transform from initial pfix to intermediate RK pfix frame. */

  double T_inrtl_to_initial_pfix[3][3]{{1.0, 0.0, 0.0},{0.0, 1.0, 0.0},{0.0, 0.0, 1.0}};   /* (--)
       Copy of the initial (spec-time) inertial->pfix transformation matrix */
  double omega{0.0}; /* (rad/s) Angular velocity of planet on z-axis */

 public:
  double propagation_time{0.0}; /* (s)
      The time over which the state will be propagated between the initial
      spec. state and the start of the integration.*/
  double time_step{1.0}; /* (s)
     The approximate time-step used to complete the propagation.  This value
     may be adjusted internally such that propagation_time is an integer
     multiple of this value.*/
  bool   apply_dispersions_before_propagation{true};/* (--)
     Flag to indicate that state dispersions are to be applied prior to
     propagation.  Default true.*/

  explicit StateInitializeWithPropagation( jeod::GravityManager & gravity_manager_in);
  ~StateInitializeWithPropagation() override = default;
  StateInitializeWithPropagation (const StateInitializeWithPropagation&) = delete;
  StateInitializeWithPropagation & operator =
                                 (const StateInitializeWithPropagation&) = delete;

  void initialize(  jeod::DynManager & dyn_manager ) override;
  void apply(  jeod::DynManager & dyn_manager ) override;

 protected:
  void propagate_state();
  void rk4_integration();
  void compute_planet_orientation (double time);
};

} // namespace cml

#endif
