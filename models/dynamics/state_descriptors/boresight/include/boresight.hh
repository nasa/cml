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
PURPOSE: (
  Boresight model provides a simple relative-position of a target-frame
  relative to a source-frame, and the angle between the
   -> x-axis of the source-frame, and
   -> the vector from the source-frame origin to the target-frame origin)

LIBRARY DEPENDENCY:
  (../src/boresight.cc)

PROGRAMMERS:
  (((Gary Turner) (OSR) (Aug 2023) (ANTARES) (initial)
   ((Zachary Bottorff) (OSR) (Dec 2026) (ANTARES) (Complete model)
  )

NOTES:
- This model has a fair amount in common with the SeparationState in that it
  models the relative state between two reference frames. The SeparationState
  is more of a Cartesian representation of the relative state, while this is
  more of a Spherical-polar representation - the relative states are measured
  based as angles from defined axes.
***********************************************************************/
#ifndef CML_BORESIGHT_HH
#define CML_BORESIGHT_HH

#include "jeod/models/utils/ref_frames/include/ref_frame.hh"
#include "jeod/models/dynamics/dyn_body/include/dyn_body.hh"
#include "cml/models/utilities/subscriptions/include/subscriptions.hh"
#include "cml/models/utilities/cml_message/include/cml_message.hh"
#include "cml/models/utilities/math_utils/include/math_utils.hh"


class Boresight : public SubscriptionBase
{
 public:
  double rel_pos[3] {}; /* (m)
    relative position of target frame wrt source frame. */
  double range {}; /* (m)
    Distance between the source and target frames. */
  double sight_angle {}; /* (rad)
    Angle between the first source-frame axis and the
    source-frame-to-target-frame vector. Analogous to a latitude
    value from 0 to pi if the first axis points north.*/
  double clock_angle {}; /* (rad)
    Angle between the second source-frame axis and the projection
    of the source-frame-to-target-frame vector on the "yz-plane" in the source
    frame. Analogous to a longitude value if the first axis is the 
    north-south axis and the second axis points toward the prime
    meridian. */
  double range_rate {}; /* (m/s)
    Rate of change of range between source and target frames, computed
    based on the velocities of each frame. */  
  double sight_angle_rate {}; /* (rad/s)
    Rate of change of sight angle, computed based on the velocities of
    each frame and the rotation of the source frame. */
  double clock_angle_rate {}; /* (rad/s)
    Rate of change of clock angle, computed based on the velocities of
    each frame and the rotation of the source frame. */
  enum AxisIndex {
    X_AXIS = 1,
    Y_AXIS = 2,
    Z_AXIS = 3,
    NEG_X_AXIS = -X_AXIS,
    NEG_Y_AXIS = -Y_AXIS,
    NEG_Z_AXIS = -Z_AXIS
  };
  
 protected:
  AxisIndex axis_indices[3] = {X_AXIS, Y_AXIS, Z_AXIS}; /* (--)
    Array of axes to specify angle definitions. sight_angle is the angle 
    between the relative position vector and the first axis. clock_angle is the angle 
    between the second axis and the relative position vector's projection on the plane
    normal to the first axis. In the case of {X_AXIS, Y_AXIS, Z_AXIS}, sight_angle 
    is the angle between the relative position vector and the x-axis, and clock_angle 
    is the angle between the y-axis and the relative position vector's projection 
    on the yz-plane, such that 0 indicates the y-axis and pi/2 indicates the z-axis.
    Negative values (i.e., NEG_X_AXIS) specify that the given axis should be inverted.
    For typical spherical coordinates as used in physics, use 
    {Z_AXIS, X_AXIS, Y_AXIS}. 
    The values 1, 2, and 3 may be used instead of X_AXIS, Y_AXIS, and Z_AXIS, respectively. */
  bool frames_subscribed {false}; /* (--)
      The DynManager has subscriptions to the necessary frames on account
      of this instance.  Used to determine whether to unsubscribe. */

 /* The state will be computed between two reference frames. These are
    identified as "source" and "target"
    Notes:
    - these cannot be references because the frames may not exist at the time
      the class is constructed.
    - the pointers are declared const, but their const-ness must be temporarily
      removed to perform subscriptions on the RefFrame objects */
  const jeod::RefFrame * source {nullptr};  /* (--)
    the origin of the boresight, the "from" side of the relation. */
  const jeod::RefFrame * target {nullptr};  /* (--)
    the target frame, the "to" side of the relation. */
  jeod::RefFrameState rel_state; /* (--)
    the relative state of the target frame with respect to the source state. */

 public:
  Boresight() {subscribe_name = "Boresight: ";}
  explicit Boresight (const std::string & name) {
    subscribe_name = "Boresight: " + name + ": ";
  }

  ~Boresight() override = default;
  Boresight (const Boresight&) = delete;
  Boresight& operator = (const Boresight&) = delete;

  void initialize() override;
  void initialize( const jeod::RefFrame & source_frame,
                   const jeod::RefFrame & target_frame);
  void initialize( const jeod::DynBody  & source_body,
                   const jeod::RefFrame & target_frame,
                   const std::string    & source_name = "");
  void initialize( const jeod::RefFrame & source_frame,
                   const jeod::DynBody  & target_body,
                   const std::string    & target_name = "");
  void initialize( const jeod::DynBody  & source_body,
                   const jeod::DynBody  & target_body,
                   const std::string    & source_name = "",
                   const std::string    & target_name = "");
  void update();
  void assign_indices(AxisIndex axis_a, AxisIndex axis_b, AxisIndex axis_c);
  void assign_indices(AxisIndex axis_indices_[3]);
  const jeod::RefFrame * get_source() {return source;}
  const jeod::RefFrame * get_target() {return target;}

 protected:
  const jeod::RefFrame * initialize_find_frame ( const jeod::DynBody & body,
                                                 const std::string & frame_name);
  void activate() override;
  void deactivate() override;
};
#endif
