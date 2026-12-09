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
PURPOSE: (A generic model to simulate subsonic wake effects)

REFERENCE:
   ((Derived from Orion Subsonic wake model for Orion by Mark McPherson)
    (CM Wake Recirculation Zone CFD Report - EG-CAP-10-134 (11/3/2010))
    (Orion Sim Data Book (06/06/2011) - Reference drag area (Cd*S_ref) for FBC))

LIBRARY DEPENDENCY:
   ((../src/subsonic_wake.cc)
    (../src/reverse_flow.cc)
    (../src/prf_model.cc))

PYTHON_MODULE: (cml)

PROGRAMMERS:
  (((Mark McPherson) (NASA/DM42) (Apr 2012) (ANTARES) (Foundation))
   ((Gary Turner) (OSR) (Mar 2016) (Antares)
                (New adaptation to meet Antares coding standards))
   ((Bingquan Wang) (OSR) (Oct 2016) (Antares)
                (Library dependency warning fixing))
   ((Daniel Ghan) (OSR) (Aug 2020) (Antares) (Clean-up and bug fixes)))

NOTES:
     Body A - The wake-producing body
     Body B - The object inside the wake
**********************************************************************/
#ifndef CML_SUBSONIC_WAKE_HH
#define CML_SUBSONIC_WAKE_HH

#include "cml/models/utilities/subscriptions/include/subscriptions.hh"

#include "wake_bodies.hh"
#include "wake_params.hh"
#include "wake_effects.hh"

namespace cml {

/*****************************************************************************
SubsonicWake
Purpose:(Replaces the old WAKE_EFFECTS struct and extends it to encapsulate
         the model functionality that was previously prototyped in
         wake_effects_exec.h.
         This is the top-level model-class.)
*****************************************************************************/
class SubsonicWake : public SubscriptionBase
{
 protected: // External references
  const WakeParams & params; /* (--) controlling parameters for the model */
  WakeEffectsOut & effects; /* (--) reverse-flow and PRF output */
  WakeGeneratingBody & objectA; /* (--) variables specific to generating body */
  WakeFollowingBody  & objectB_ref;  /* (--) variables specific to following body */

 public:
  WakePrfModel        prf_model; /* (--) the pressure-recovery-fraction model.*/
  WakeReverseFlow     rev_flow;  /* (--) the reverse-flow model. */

  bool use_prf_model{false}; /* (--) whether to use the PRF model. */
  bool use_rev_flow{false};  /* (--) whether to use the rev-flow model. */

 protected:
  // These flags are used to determine whether to unsubscribe from the effect
  // models. The use_prf_model and use_rev_flow flags cannot be used for this
  // purpose because they are public and could be changed anytime.
  bool subd_prf{false};  /* (--) Whether subscribed to the PRF model */
  bool subd_revflow{false}; /* (--) Whether subscribed to the rev-flow model*/

 public:
  SubsonicWake(const WakeParams & params_in,
               WakeGeneratingBody & objectA_in,
               WakeFollowingBody  & objectB_in,
               WakeEffectsOut & effects_output);
  ~SubsonicWake() override = default;
  SubsonicWake (const SubsonicWake& rhs) = delete;
  SubsonicWake& operator = (const SubsonicWake& rhs) = delete;

  void initialize() override;
  void update();

 protected:
  void activate() override;
  void deactivate() override;
  virtual void query_objB()=0; // just to make it abstract
};

/*****************************************************************************
SubsonicWakeNoForce
Purpose:(SubsonicWake with no forces on the following body calculated)
*****************************************************************************/
class SubsonicWakeNoForce : public SubsonicWake
{
 public:
  WakeFollowingBodyNoForce objectB; /* (--) the following body. */

  SubsonicWakeNoForce(
     const double & bodyB_area_in,
     const double * bodyB_inertial_pos_in,
     const double * bodyB_inertial_vel_in,
     const WakeParams & params_in,
     WakeGeneratingBody & objectA_in,
     WakeEffectsOut & effects_output);
  SubsonicWakeNoForce (const SubsonicWakeNoForce& rhs) = delete;
  SubsonicWakeNoForce& operator = (const SubsonicWakeNoForce& rhs) = delete;

 protected:
  void query_objB() override{} // just to make it instantiable
};

/*****************************************************************************
SubsonicWakeWithForce
Purpose:(SubsonicWake with forces on the following body calculated)
*****************************************************************************/
class SubsonicWakeWithForce : public SubsonicWake
{
 public:
  WakeFollowingBodyWithForce objectB; /* (--) the following body.*/

  SubsonicWakeWithForce(
     const double & bodyB_area_in,
     const double * bodyB_inertial_pos_in,
     const double * bodyB_inertial_vel_in,
     const double (& bodyB_T_inrtl_to_body_in)[3][3],
     const double (& bodyB_T_struc_to_body_in)[3][3],
     const WakeParams & params_in,
     WakeGeneratingBody & objectA_in,
     WakeEffectsOut & effects_output);
  SubsonicWakeWithForce (const SubsonicWakeWithForce& rhs) = delete;
  SubsonicWakeWithForce& operator = (const SubsonicWakeWithForce& rhs) = delete;

  void deactivate() override;

 protected:
  void query_objB() override{} // just to make it instantiable
};

} // namespace cml

#endif
