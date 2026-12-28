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
   (The ExtendedPlanetaryDerivedState extends the PlanetaryDerivedState to
    provide vehicle state with respect to various frames, including
    Topocentric/Topodetic NED, Boost Reference, Plumbline,
    Launch Range, Landing Range, EI Range, Range Safety,
    Pad SEU and left-handed pad frames,
    Hang and Roll angles )

LIBRARY DEPENDENCIES:
    ((../src/extended_planetary_derived_state.cc)
     (../src/topo_container.cc)
    )

PYTHON_MODULE: (cml)

PROGRAMMERS:
   (((Gary Turner) (OSR) (June 2014)
                   (New implementation of PlanetaryDerivedState for Antares))
    ((Bingquan Wang) (OSR) (May 2017)
                   (Moved the method acos_proctd into cml/models/utilities/math_utils))
    ((Dan Jordan) (Jacobs/JETS) (July 2017)
                   (EM1 V&V cleanup))
   )
 ******************************************************************************/

#ifndef CML_EXTENDED_PLANETARY_DERIVED_STATE_HH
#define CML_EXTENDED_PLANETARY_DERIVED_STATE_HH

#include "jeod/models/dynamics/dyn_body/include/dyn_body.hh"
#include "jeod/models/dynamics/derived_state/include/planetary_derived_state.hh"
#include "cml/models/dynamics/state_descriptors/range/include/range_from_pfix_reference.hh"
#include "cml/models/dynamics/state_descriptors/range/include/range_to_pfix_reference.hh"
#include "cml/models/utilities/subscriptions/include/subscriptions.hh"

#include "range_safety_data.hh"
#include "topo_container.hh"
#include "point_to_point.hh"

namespace jeod {
class DynManager;
}

namespace cml {

/*****************************************************************************
ExtendedPlanetaryDerivedState
Purpose:(Provides a plethora of options for expressing the state relative
         to a planet.)
*****************************************************************************/
class ExtendedPlanetaryDerivedState : public jeod::PlanetaryDerivedState,
                                      public SubscriptionBase
{
 public:
  // Reference vectors for hang and roll angles
  double hang_angle_body_vec[3]{};    /* (--) Unit body vector used for hang angle */
  double roll_wrt_hdg_body_vec[3]{};  /*  (--)
           Unit body vector use for roll angle wrt heading*/

  // Reference point coordinates for boost reference and plumbline frames
  double br_ref_longitude{0.0};        /* (rad) Longitude of boost-reference
                                           origin.*/
  double br_ref_geodetic_latitude{0.0};/* (rad) Geodetic latitude of boost-
                                           reference origin */
  double pl_ref_longitude{0.0};        /* (rad) Longitude of plumbline origin */
  double pl_ref_geodetic_latitude{0.0};/* (rad) Geodetic latitude of plumbline
                                           origin */
  double pl_ref_azimuth{0.0};          /* (rad) Reference azimuth for plumbline
                                                frame */

  // OUTPUT VALUES:

  RangeFromPfixReference launch_range;  /* (--) Range from user-specified
                                                launch site to vehicle */
  RangeToPfixReference   landing_range; /* (--) Range from vehicle to
                                                user-specified landing site */
  RangeFromPfixReference entry_range;   /* (--) Range from user-specified
                                                location of entry interface
                                                to the vehicle */

  // Positions
  double topocentric_altitude{0.0};  /* (m)  radial above the ellipsoid. */
  PointToPointManager pt_to_pt;      /* (--) the set of pt-to-pt computations
                                             between a vehicle point and a
                                             planetary point.*/

  // Range Safety Data:
  RangeSafetyData range_safety;   /* (--) Range safety data, state values in
                                          the pad and VRT frames */

  TopoContainer topodetic;   /* (--) State values in the topodetic NED frame */
  TopoContainer topocentric; /* (--) State values in the topocentric NED frame*/

  // Velocity - inertial
  double inrtl_vel_mag{0.0}; /* (m/s) Magnitude of the inertial velocity.*/

  // Velocity - Planet-relative:
  double relative_vel[3]{}; /* (m/s) Planet-relative velocity (expressed
                                     in inrtl) */
  double relative_vel_mag{0.0}; /* (m/s) Magnitude of relative_vel */
  double pfix_rel_vel[3]{}; /* (m/s) Planet-relative velocity (expressed
                                     in pfix) */

  // Planet-relative acceleration - pfix cartesian:
  double relative_accel[3]{}; /* (m/s2) Planet-relative acceleration vector*/

  // Transformation matrices
  double T_inrtl_br[3][3]{{1.0, 0.0, 0.0},{0.0, 1.0, 0.0},{0.0, 0.0, 1.0}}; /* (--) Inertial-to-boost-reference */
  double T_inrtl_pl[3][3]{{1.0, 0.0, 0.0},{0.0, 1.0, 0.0},{0.0, 0.0, 1.0}}; /* (--) Inertial-to-plumbline */

  // Euler angles
  double E_br_body_YPR[3]{}; /* (rad) Boost reference to body Yaw-Pitch-Roll */
  double E_pl_body_PYR[3]{}; /* (rad) Plumbline to body Pitch-Yaw-Roll */

  // Hang and roll angles
  double hang_angle{0.0}; /* (rad) Angle between the Topodetic-Z (down)
                                    vector and a unit vector specified in
                                    the body frame */

  double roll_wrt_heading{0.0}; /* (rad)
           Angle between the horizontal projection of the Topodetic relative
           velocity vector and a unit vector specified in the body frame and
           projected onto the Topodetic horizontal plane.*/
 protected:
   // Protected counts of number of models requiring this particular feature
   // Models that increment this count should decrement it
   // Users should use sub/unsub-scribe_* methods, which increment/decrement
   // these counts and also make sure that initialization has been performed
   // when applicable
   int calc_rel_vel{0};                  /* (--)
       subscription-count to rel-vel computation. */
   int calc_topocentric{0};              /* (--)
       subscription-count to topocentric computation.*/
   int calc_topocentric_altitude{0};     /* (--)
       subscription-count to topocentric-altitude computation.
       Separated from topocentric primarily so that it can be called without
       invoking the full topocentric.  */
   int calc_topodetic{0};                /* (--)
       subscription-count to topodetic computation.*/
   int calc_pt_to_pt{0};                 /* (--)
       subscription-count to point-to-point computations.*/

   int calc_boost_reference{0};          /* (--)
       subscription-count to boost-ref computation.*/
   int calc_plumbline{0};                /* (--)
       subscription-count to plumbline computation.*/
   int calc_range_safety{0};             /* (--)
       subscription-count to computation.*/
   int calc_hang_roll{0};                /* (--)
       subscription-count to hang-roll computation.*/

   bool boost_ref_initialized{false};    /* (--)
       internal flag; boost-ref init method processed*/
   bool plumbline_initialized{false};    /* (--)
       internal flag; plumbline init method processed*/
   bool range_safety_initialized{false}; /* (--)
        internal flag; range-safety init method processed*/
   bool using_launch_range{false};       /* (--)
       internal flag; subscription to launch range model.
       NOTE - only used during initialization, run-time queries ping the
       launch-range active flag directly.  So once this is set, it is never
       unset, even if all subscriptions go away.*/
   bool using_landing_range{false};      /* (--)
       internal flag; subscription to landing range model.
       NOTE - only used during initialization, run-time queries ping the
       landing-range active flag directly.  So once this is set, it is never
       unset, even if all subscriptions go away.*/
   bool using_entry_range{false};        /* (--)
       internal flag; subscription to entry range model.
       NOTE - only used during initialization, run-time queries ping the
       entry-range active flag directly.  So once this is set, it is never
       unset, even if all subscriptions go away.*/


 public:

   ExtendedPlanetaryDerivedState();
   ~ExtendedPlanetaryDerivedState() override = default;
   ExtendedPlanetaryDerivedState (const ExtendedPlanetaryDerivedState & rhs) = delete;
   ExtendedPlanetaryDerivedState & operator = (const ExtendedPlanetaryDerivedState & rhs) = delete;

   void initialize(jeod::DynBody & subject_body, jeod::DynManager & dyn_manager) override;

   void update() override;

   void subscribe_rel_vel()              { calc_rel_vel++;}
   void subscribe_topocentric()          { calc_topocentric++;}
   void subscribe_topocentric_altitude() { calc_topocentric_altitude++;}
   void subscribe_topodetic()            { calc_topodetic++;}
   void subscribe_pt_to_pt()             { calc_pt_to_pt++;}
   void subscribe_hang_roll();
   void subscribe_boost_reference();
   void subscribe_plumbline();
   void subscribe_launch_range();
   void subscribe_landing_range();
   void subscribe_entry_range();
   void subscribe_range_safety();

   /*****************************************************************************
   unsubscribe_*()()
   Purpose: Decrement subscription of submodels by one
   *****************************************************************************/
   void unsubscribe_rel_vel()              {calc_rel_vel--;}
   void unsubscribe_topocentric()          {calc_topocentric--;}
   void unsubscribe_topocentric_altitude() {calc_topocentric_altitude--;}
   void unsubscribe_topodetic()            {calc_topodetic--;}
   void unsubscribe_pt_to_pt()             {calc_pt_to_pt--;}
   void unsubscribe_hang_roll()            {calc_hang_roll--;}
   void unsubscribe_boost_reference()      {calc_boost_reference--;}
   void unsubscribe_plumbline()            {calc_plumbline--;}
   void unsubscribe_launch_range()         {launch_range.unsubscribe();}
   void unsubscribe_landing_range()        {landing_range.unsubscribe();}
   void unsubscribe_entry_range()          {entry_range.unsubscribe();}
   void unsubscribe_range_safety()         {calc_range_safety--;}


   /*****************************************************************************
   is*_subscribed()
   Purpose: Return whether or not model has at least one subscription to
            submodels
   *****************************************************************************/
   bool is_rel_vel_subscribed() const       {return (calc_rel_vel > 0);}
   bool is_topocentric_subscribed() const   {return (calc_topocentric > 0);}
   bool is_topocentric_altitude_subscribed() const {return (calc_topocentric_altitude > 0);}
   bool is_topodetic_subscribed() const     {return (calc_topodetic > 0);}
   bool is_pt_to_pt_subscribed() const      {return (calc_pt_to_pt > 0);}
   bool is_hang_roll_subscribed() const     {return (calc_hang_roll > 0);}
   bool is_boost_reference_subscribed() const {return (calc_boost_reference>0);}
   bool is_plumbline_subscribed() const     {return (calc_plumbline > 0);}
   bool is_launch_range_subscribed() const  {return (using_launch_range);}
   bool is_landing_range_subscribed() const {return (using_landing_range);}
   bool is_entry_range_subscribed() const   {return (using_entry_range);}
   bool is_range_safety_subscribed() const  {return (calc_range_safety > 0);}

protected:
   void init_boost_reference();
   void init_plumbline();
   void init_range_safety();
   void activate() override  { active = true; update();}
   void calculate_topocentric_altitude();
   void calculate_relative_vel();
   void calculate_relative_accel();
   void hang_roll();
   void analyze_range_safety();
};

} // namespace cml

#endif
