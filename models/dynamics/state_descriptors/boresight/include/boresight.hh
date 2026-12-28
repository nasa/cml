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

PYTHON_MODULE: (cml)

PROGRAMMERS:
  (((Gary Turner) (OSR) (Aug 2023) (ANTARES) (initial)
   ((Zachary Bottorff) (OSR) (Dec 2026) (ANTARES) (Complete model)
  )
***********************************************************************/
#ifndef CML_BORESIGHT_HH
#define CML_BORESIGHT_HH

#include "jeod/models/dynamics/dyn_body/include/dyn_body.hh"
#include "jeod/models/utils/ref_frames/include/ref_frame.hh"
#include "jeod/models/utils/ref_frames/include/ref_frame_state.hh"
#include "cml/models/utilities/subscriptions/include/subscriptions.hh"
#include "cml/models/utilities/cml_message/include/cml_message.hh"
#include <string>

namespace cml {

/**
 * Computes the relative position of a target frame with respect to a source frame,
 * and calculates the angle between the chosen source frame and vector pointing to
 * the target frame.
 *
 * @note This model has a fair amount in common with the SeparationState in that it
 *       models the relative state between two reference frames. The SeparationState
 *       is more of a Cartesian representation of the relative state, while this is
 *       more of a Spherical-polar representation - the relative states are measured
 *       based as angles from defined axes.
 */
class Boresight : public SubscriptionBase
{
public:
  double rel_pos[3] {}; /**< (m)
    Relative position of target frame with respect to the source frame,
    expressed in the source frame. */
  double range {}; /**< (m)
    Distance between the source and target frames. */
  double sight_angle {}; /**< (rad)
    Angle between the first source-frame axis and the
    source-frame-to-target-frame vector. Analogous to a latitude
    value from 0 to @f$ \pi @f$ if the first axis points north. */
  double clock_angle {}; /**< (rad)
    Angle between the second source-frame axis and the projection
    of the source-frame-to-target-frame vector on the "yz-plane" in the source
    frame. Analogous to a longitude value if the first axis is the
    north-south axis and the second axis points toward the prime
    meridian. */
  double range_rate {}; /**< (m/s)
    Rate of change of range between source and target frames, computed
    based on the velocities of each frame. */
  double sight_angle_rate {}; /**< (rad/s)
    Rate of change of sight angle, computed based on the velocities of
    each frame and the rotation of the source frame. */
  double clock_angle_rate {}; /**< (rad/s)
    Rate of change of clock angle, computed based on the velocities of
    each frame and the rotation of the source frame. */

  /**
   * Used to specify the convention to use for the sight angle and clock
   * angle
   *
   * Specified relative to the source-frame.
   */
  enum AxisIndex {
    X_AXIS = 1, /**< Source-frame +X axis */
    Y_AXIS = 2, /**< Source-frame +Y axis */
    Z_AXIS = 3, /**< Source-frame +Z axis */
    NEG_X_AXIS = -X_AXIS, /**< Source-frame -X axis */
    NEG_Y_AXIS = -Y_AXIS, /**< Source-frame -Y axis */
    NEG_Z_AXIS = -Z_AXIS, /**< Source-frame -Z axis */
  };

protected:
  AxisIndex axis_indices[3] = {X_AXIS, Y_AXIS, Z_AXIS}; /**< (--)
    Array of axes to specify angle definitions. #sight_angle is the angle
    between the relative position vector and the first axis. #clock_angle is the angle
    between the second axis and the relative position vector's projection on the plane
    normal to the first axis. In the case of {X_AXIS, Y_AXIS, Z_AXIS}, sight_angle
    is the angle between the relative position vector and the x-axis, and clock_angle
    is the angle between the y-axis and the relative position vector's projection
    on the yz-plane, such that 0 indicates the y-axis and @f$ \frac{\pi}{2} @f$ indicates the z-axis.
    Negative values (i.e., NEG_X_AXIS) specify that the given axis should be inverted.
    For typical spherical coordinates as used in physics, use
    {Z_AXIS, X_AXIS, Y_AXIS}.
    The values 1, 2, and 3 may be used instead of X_AXIS, Y_AXIS, and Z_AXIS, respectively. */
  bool frames_subscribed {false}; /**< (--)
      The DynManager has subscriptions to the necessary frames on account
      of this instance. Used to determine whether to unsubscribe. */

  /* The state will be computed between two reference frames. These are
     identified as "source" and "target"
     Notes:
     - these cannot be references because the frames may not exist at the time
       the class is constructed.
     - the pointers are declared const, but their const-ness must be temporarily
       removed to perform subscriptions on the RefFrame objects */
  const jeod::RefFrame * source {nullptr};  /**< (--)
    The origin of the boresight, the "from" side of the relation. */
  const jeod::RefFrame * target {nullptr};  /**< (--)
    The target frame, the "to" side of the relation. */
  jeod::RefFrameState rel_state; /**< (--)
    The relative state of the target frame with respect to the source state. */

public:
  /**
   * Default constructor
   */
  Boresight() {subscribe_name = "Boresight: ";}

  /**
   * Construct the boresight with a specific name to use in debugging
   *
   * @param[in] name Boresight instance name
   */
  explicit Boresight (const std::string & name) {
    subscribe_name = "Boresight: " + name + ": ";
  }

  /**
   * Copy constructor deleted
   */
  Boresight (const Boresight&) = delete;

  /**
   * Copy assignment operator deleted
   */
  Boresight& operator = (const Boresight&) = delete;

  /**
   * Guards against attempted initialization without properly specifying
   * the source-frame and target-frame
   *
   * Call one of the other initialize functions instead.
   */
  void initialize() override;

  /**
   * Initialize the model with two existing reference frames
   *
   * @param[in] source_frame Source-frame of the boresight
   * @param[in] target_frame Target-frame the boresight is observing
   */
  void initialize( const jeod::RefFrame & source_frame,
                   const jeod::RefFrame & target_frame);

  /**
   * Initialize the model with a source body and target-frame
   *
   * The source-frame is obtained by locating the vehicle point
   * `source_name` on the source body. If `source_name` is empty,
   * the body's composite frame is used.
   *
   * @param[in] source_body Body on which the source-frame is located
   * @param[in] target_frame Target-frame the boresight is observing
   * @param[in] source_name Vehicle point name used to find the
   *                        source-frame. If empty, the vehicle's
   *                        composite body frame is used.
   */
  void initialize( const jeod::DynBody  & source_body,
                   const jeod::RefFrame & target_frame,
                   const std::string    & source_name = "");

  /**
   * Initialize the model with a source-frame and target body
   *
   * The target-frame is obtained by locating the vehicle point
   * `target_name` on the target body. If `target_name` is empty,
   * the body's composite frame is used.
   *
   * @param[in] source_frame Source-frame of the boresight
   * @param[in] target_body Body on which the target-frame is located
   * @param[in] target_name Vehicle point name used to find the
   *                        target-frame. If empty, the vehicle's
   *                        composite body frame is used.
   */
  void initialize( const jeod::RefFrame & source_frame,
                   const jeod::DynBody  & target_body,
                   const std::string    & target_name = "");

  /**
   * Initialize the model with a source body and target body
   *
   * The source and target reference frames are obtained by locating the
   * vehicle point named `source_name` and `target_name`, respectively.
   * If the source and/or target names are empty, their respective body's
   * composite frame is used.
   *
   * @param[in] source_body Body on which the source-frame is located
   * @param[in] target_body Body on which the target-frame is located
   * @param[in] source_name Vehicle point name used to find the
   *                        source-frame. If empty, the vehicle's
   *                        composite body frame is used.
   * @param[in] target_name Vehicle point name used to find the
   *                        target-frame. If empty, the vehicle's
   *                        composite body frame is used.
   */
  void initialize( const jeod::DynBody  & source_body,
                   const jeod::DynBody  & target_body,
                   const std::string    & source_name = "",
                   const std::string    & target_name = "");

  /**
   * Update the relative position and boresight angles
   */
  void update();

  /**
   * Assign new values to #axis_indices
   *
   * Used to specify the convention used to calculate the #sight_angle, #clock_angle and
   * relative states. The inputs are checked for validity. For the inputs to be valid, an
   * X, Y, and Z axis must be provided once each. They can be positive or negative.
   *
   * @param[in] axis_a The first source-frame axis. The angle between this axis and the
   *                   source-frame-to-target-frame position vector determines the
   *                   #sight_angle.
   * @param[in] axis_b The second source-frame axis. The angle between this axis and the
   *                   projection of the source-frame-to-target-frame vector onto the
   *                   source-frame YZ-plane determines the #clock_angle.
   * @param[in] axis_c Completes the coordinate system.
   *
   * @note If the inputs are determined to be invalid, the original axis indices will
   *       remain unmodified.
   * @see AxisIndex
   */
  void assign_indices(const AxisIndex axis_a, const AxisIndex axis_b, const AxisIndex axis_c);

  /**
   * Assign new values to #axis_indices
   *
   * Identical to @ref assign_indices(const AxisIndex, const AxisIndex, const AxisIndex)
   * but with an array as an input. See that function for detailed usage guidelines.
   *
   * @param[in] axis_indices_ The new axes to use for calculating #sight_angle and
   *                          #clock_angle.
   */
  void assign_indices(const AxisIndex (&axis_indices_)[3]);

  /**
   * @return Pointer to the source-frame
   */
  const jeod::RefFrame * get_source() const {return source;}

  /**
   * @return Pointer to the target-frame
   */
  const jeod::RefFrame * get_target() const {return target;}

protected:
  /**
   * Called as part of the subscription process
   *
   * Switches the model on.
   *
   * @see SubscriptionBase::subscribe
   */
  void activate() override;

  /**
   * Called as part of the unsubscription process
   *
   * Switches the model off.
   *
   * @see SubscriptionBase::unsubscribe
   */
  void deactivate() override;
};

} // namespace cml

#endif
