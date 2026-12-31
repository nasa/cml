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

LIBRARY DEPENDENCIES:
  ((cml/models/utilities/cml_message/src/cml_message.cc))

PROGRAMMERS:
  (((Gary Turner) (OSR) (Aug 2023) (ANTARES)
    (initial, simplified version of the more comprehensive SeparationState.))
   ((Zachary Bottorff) (OSR) (Dec 2026) (ANTARES)
    (Added clock_angle and rates of change))
  )
***********************************************************************/

#include "../include/boresight.hh"
#include "jeod/models/utils/ref_frames/include/ref_frame.hh"
#include "jeod/models/dynamics/dyn_body/include/dyn_body.hh"
#include "jeod/models/utils/math/include/vector3.hh"
#include "cml/models/utilities/subscriptions/include/subscriptions.hh"
#include "cml/models/utilities/cml_message/include/cml_message.hh"
#include "cml/models/utilities/math_utils/include/math_utils.hh"
#include <algorithm>
#include <cmath>
#include <iterator>
#include <string>
#include <cstddef>
#include <limits>

namespace {

/**
 * Retrieve the requested reference frame from a DynBody and a vehicle point name
 *
 * @param[in] body Vehicle body
 * @param[in] vehicle_point_name Vehicle point name
 * @return The reference frame
 */
const jeod::RefFrame *
initialize_find_frame( const jeod::DynBody & body,
                       const std::string   & vehicle_point_name)
{
  const jeod::RefFrame * frame = nullptr;
  if (vehicle_point_name.empty()) {
    frame = &body.composite_body;
  } else {
    frame = body.find_vehicle_point(vehicle_point_name);
  }

  if (frame == nullptr) {
    CMLMessage::fail ( __FILE__, __LINE__,
      "Boresight initialization INVALID NAME:\n"
      "Could not find a vehicle point named ",vehicle_point_name," on vehicle ",
      body.name.get_name(),"\n");
  }
  return frame;
}

/**
 * Determine whether the provided axis indices form a valid right-handed basis
 *
 * The basis is right-handed when its scalar triple product is positive:
 * $$ (\mathbf{a}_0 \times \mathbf{a}_1) \cdot \mathbf{a}_2 > 0 $$
 *
 * @param[in] axis_indices The source-frame axes
 * @return `true` if the provided axes form a right-handed basis
 *
 * @pre The indices have been checked to make sure each value is within [-3, -1]
 *      or [1, 3].
 */
bool
is_valid_basis(const Boresight::AxisIndex (&axis_indices)[3])
{
  // Convert the unsigned axis value to its zero-based Cartesian component and apply its
  // direction sign.
  const auto to_unit_vector = [](const Boresight::AxisIndex axis, double (&vector)[3]) {
    const auto component = static_cast<std::size_t>(std::abs(axis) - 1);
    vector[component] = std::copysign(1.0, axis);
  };

  // Convert the signed axis indices to signed Cartesian unit vectors.
  double axis_0[3] {};
  double axis_1[3] {};
  double axis_2[3] {};
  to_unit_vector(axis_indices[0], axis_0);
  to_unit_vector(axis_indices[1], axis_1);
  to_unit_vector(axis_indices[2], axis_2);

  double cross_product[3];
  jeod::Vector3::cross(axis_0, axis_1, cross_product);
  return jeod::Vector3::dot(cross_product, axis_2) > 0.0;
}

}

// Initialize the model with two existing reference frames
void
Boresight::initialize( const jeod::RefFrame & source_frame,
                       const jeod::RefFrame & target_frame)
{
  if (!enabled) {
    return;
  }
  source = &source_frame;
  target = &target_frame;
  SubscriptionBase::initialize();
}

// Initialize the model with a source body and target-frame
void
Boresight::initialize( const jeod::DynBody  & source_body,
                       const jeod::RefFrame & target_frame,
                       const std::string    & source_name)
{
  if (!enabled) {
    return;
  }
  target = &target_frame;
  /* Check the source frame:
     If an empty string is passed in, this defaults to the body's
     composite-body frame.  Otherwise, the source body must have a vehicle
     point named 'source_name'.  If it does, the source frame will be assigned
     to the frame based on that vehicle point.  If no such point exists, the
     model fails with a terminal fault.*/
  source = initialize_find_frame( source_body, source_name);
  SubscriptionBase::initialize();
}

// Initialize the model with a source-frame and target body
void
Boresight::initialize( const jeod::RefFrame & source_frame,
                       const jeod::DynBody  & target_body,
                       const std::string    & target_name)
{
  if (!enabled) {
    return;
  }
  source = &source_frame;
  // Check the target frame, see notes in previous initialize option:
  target = initialize_find_frame( target_body, target_name);
  SubscriptionBase::initialize();
}

// Initialize the model with a source body and target body
void
Boresight::initialize( const jeod::DynBody  & source_body,
                       const jeod::DynBody  & target_body,
                       const std::string    & source_name,
                       const std::string    & target_name)
{
  if (!enabled) {
    return;
  }
  source = initialize_find_frame( source_body, source_name);
  target = initialize_find_frame( target_body, target_name);
  SubscriptionBase::initialize();
}

// Fallback initialization method inherited from SubscriptionBase
void
Boresight::initialize()
{
  if (enabled && !initialized) {
    CMLMessage::fail( __FILE__,__LINE__,
      "Boresight initialization requires identification of the intended\n"
      "reference frames and that has not been provided.\n"
      "Initialization failed.\n");
  }
}

// Update the relative states
void
Boresight::update()
{
  if (!active) {
    return;
  }

  /* Method is active and Frames are computed.
    Compute the relative position of the target from the source.*/
  target->compute_relative_state( *source,
                                 rel_state);
  // Save relative position
  jeod::Vector3::copy(rel_state.trans.position, rel_pos);
  // Make a temporary copy
  jeod::RefFrameState temp_rel_state{rel_state};

  // Transform based on axis_indices provided so that temp_rel_state measures
  // sight angle off of the x-axis and clock angle as the projection onto the yz-plane
  // starting from the y-axis and increasing toward the z-axis.
  // Note: jeod::Vector3::transform() does not preserve -0.0 representations, which
  // std::atan2() is sensitive to. The reason is that 0.0 + -0.0 = 0.0 when using standard
  // rounding mode.
  for (std::size_t i = 0; i < 3; ++i) {
    temp_rel_state.trans.position[i] =  rel_state.trans.position[std::abs(axis_indices[i])-1]
                                        * std::copysign(1.0, axis_indices[i]);
    temp_rel_state.trans.velocity[i] =  rel_state.trans.velocity[std::abs(axis_indices[i])-1]
                                        * std::copysign(1.0, axis_indices[i]);
  }
    
  // Compute values
  range = MathUtils::vec_mag(temp_rel_state.trans.position);
  const double r_yz = MathUtils::vec_mag_yz(temp_rel_state.trans.position);
  sight_angle = std::atan2( r_yz,
                            temp_rel_state.trans.position[0]);
  clock_angle = std::atan2( temp_rel_state.trans.position[2],
                            temp_rel_state.trans.position[1]);
  // Unit vector in the direction of target frame
  double unit_range[3];
  jeod::Vector3::normalize( temp_rel_state.trans.position,
                            unit_range);
  if (jeod::Vector3::vmag(unit_range) < std::numeric_limits<double>::epsilon()) {
    unit_range[0] = std::copysign(1.0, temp_rel_state.trans.position[0]);
    unit_range[1] = std::copysign(0.0, temp_rel_state.trans.position[1]);
    unit_range[2] = std::copysign(0.0, temp_rel_state.trans.position[2]);
  }
  range_rate = jeod::Vector3::dot(temp_rel_state.trans.velocity,
                                  unit_range);

  // sin(sight_angle) = r_yz / range
  // if r_yz == +0 and x == +0, sin(sight_angle) == +0
  // if r_yz == +0 and x == -0, sin(sight_angle) == +0
  const double sin_sight_angle = MathUtils::divide_protected(r_yz,
                                                             range,
                                                             0.0,
                                                             false);
  // cos(sight_angle) = x / range
  // if r_yz == +0 and x == +0, cos(sight_angle) == +1
  // if r_yz == +0 and x == -0, cos(sight_angle) == -1
  const double cos_sight_angle = MathUtils::divide_protected(temp_rel_state.trans.position[0],
                                                             range,
                                                             std::copysign(1.0,
                                                                           temp_rel_state.trans.position[0]),
                                                             false);
  // sin(clock_angle) = z / r_yz
  // if y == +0 and z == +0, sin(clock_angle == +0) == +0
  // if y == +0 and z == -0, sin(clock_angle == -0) == -0
  // if y == -0 and z == +0, sin(clock_angle == +pi) == +0
  // if y == -0 and z == -0, sin(clock_angle == -pi) == -0
  const double sin_clock_angle = MathUtils::divide_protected(temp_rel_state.trans.position[2],
                                                             r_yz,
                                                             std::copysign(0.0,
                                                                           temp_rel_state.trans.position[2]),
                                                             false);
  // cos(clock_angle) = y / r_yz
  // if y == +0 and z == +0, cos(clock_angle == +0) == +1
  // if y == +0 and z == -0, cos(clock_angle == -0) == -1
  // if y == -0 and z == +0, cos(clock_angle == +pi) == -1
  // if y == -0 and z == -0, cos(clock_angle == -pi) == +1
  const double cos_clock_angle = MathUtils::divide_protected(temp_rel_state.trans.position[1],
                                                             r_yz,
                                                             std::copysign(1.0,
                                                                           temp_rel_state.trans.position[1]
                                                                           * temp_rel_state.trans.position[2]),
                                                             false);

  // Unit vector in the direction of increasing clock angle
  const double unit_clock_angle[3] {0.0,
                                    -sin_clock_angle,
                                    cos_clock_angle};

  // Unit vector in the direction of increasing sight angle
  const double unit_sight_angle[3] {-sin_sight_angle,
                                    cos_clock_angle * cos_sight_angle,
                                    sin_clock_angle * cos_sight_angle};
  
  // Compute angle rates in m/s
  const double sight_angle_rate_mps = jeod::Vector3::dot(temp_rel_state.trans.velocity,
                                                         unit_sight_angle);
  const double clock_angle_rate_mps = jeod::Vector3::dot(temp_rel_state.trans.velocity,
                                                         unit_clock_angle);
  // Convert from m/s to rad/s
  // if range == 0 and rel_velocity != 0, angular velocities will be
  // infinite when measured in rad/s. Unfortunately, MathUtils::divide_protected
  // only allows for a CMLMessage::warn or a CMLMessage::fail, where a
  // CMLMessage::error is most appropriate here 
  sight_angle_rate = sight_angle_rate_mps / range;
  if (std::isnan(sight_angle_rate) || std::isinf(sight_angle_rate)) {
    sight_angle_rate = std::copysign(0.0, sight_angle_rate_mps * range);
    CMLMessage::error( __FILE__, __LINE__,
      "Divided by zero or overflow.\n"
      "The division of ",
      CMLMessage::printf_fmt("%8.6e", sight_angle_rate_mps), " / ",
      CMLMessage::printf_fmt("%8.6e", range), " is div-0 or overflow,\n"
      " and the result is set as ", sight_angle_rate, ".");
  }
  clock_angle_rate = clock_angle_rate_mps / range;
  if (std::isnan(clock_angle_rate) || std::isinf(clock_angle_rate)) {
    clock_angle_rate = std::copysign(0.0, clock_angle_rate_mps * range);
    CMLMessage::error( __FILE__, __LINE__,
      "Divided by zero or overflow.\n"
      "The division of ",
      CMLMessage::printf_fmt("%8.6e", clock_angle_rate_mps), " / ",
      CMLMessage::printf_fmt("%8.6e", range), " is div-0 or overflow,\n"
      " and the result is set as ", clock_angle_rate, ".");
  }
}

/*
 * Uses a `const_cast` to temporarily remove const-ness from the source-frame
 * and target-frame so that `subscribe()` can be performed on the associated
 * `jeod::RefFrame` objects.
 */
void
Boresight::activate()
{
  //  Ensure subscription to the RefFrame reference frames (this makes
  //  the DynManager compute their state)
  if (!frames_subscribed) {
    const_cast<jeod::RefFrame *>(source)->subscribe();
    const_cast<jeod::RefFrame *>(target)->subscribe();
    frames_subscribed = true;
  }
  active = true;
  update();
}

/*
 * Uses a `const_cast` to temporarily remove const-ness from the source-frame
 * and target-frame so that `unsubscribe()` can be performed on the associated
 * `jeod::RefFrame` objects.
 */
void Boresight::deactivate()
{
  /* unsubscribe to the RefFrame reference frames. This stops this
     method from requiring the DynManager to compute their state. */
  if (frames_subscribed) {
    const_cast<jeod::RefFrame *>(source)->unsubscribe();
    const_cast<jeod::RefFrame *>(target)->unsubscribe();
    frames_subscribed = false;
  }
  active = false;
}

// Assign new values to axis_indices
void Boresight::assign_indices( const AxisIndex axis_a,
                                const AxisIndex axis_b,
                                const AxisIndex axis_c)
{
  // Make into array and call primary implementation
  const AxisIndex index_array[3] = {axis_a, axis_b, axis_c};
  assign_indices(index_array);
}

// Assign new values to axis_indices
void Boresight::assign_indices(const AxisIndex (&axis_indices_)[3])
{
  // Store the presence of each axis (X, Y, Z) in a bit mask. Loop over each input
  // and make sure each axis is present only once.
  unsigned int axis_presence = 0U;
  for (const int index : axis_indices_) {
    if (index == 0 || index < -3 || index > 3) {
      CMLMessage::error( __FILE__, __LINE__,
          "Boresight axis index assignment INVALID INDEX:\n"
          "Could not assign index ", index,
          " because index must be nonzero values\n"
          "between -3 and 3, inclusive.\n"
          "Disabling boresight.\n");
      disable();
      return;
    }

    // A previously set bit means both signed directions of one source-frame
    // axis were specified, such as X_AXIS and NEG_X_AXIS.
    const auto axis_bit = 1U << static_cast<unsigned int>(std::abs(index) - 1);
    if ((axis_presence & axis_bit) != 0U) {
      CMLMessage::error(
          __FILE__, __LINE__,
          "Boresight axis index assignment DUPLICATE INDEX:\n"
          "Could not assign axes because an X, Y, or Z axis was specified "
          "more than once.\n"
          "Disabling boresight.\n");
      disable();
      return;
    }

    axis_presence |= axis_bit;
  }

  // Warn the user if this is a left-handed basis.
  if (!is_valid_basis(axis_indices_)) {
    CMLMessage::warn(__FILE__, __LINE__,
      "Boresight axis index assignment received a left-handed basis.");
  }

  std::copy(axis_indices_, std::end(axis_indices_), axis_indices);
}
