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
#include <cmath>
#include <string>
#include <cstddef>

/********************************************************************************
initialize
Purpose: Initializes the class
Notes
  - There are 4 different methods provided involving different combinations of
    known frames and known vehicle-point-names.
  - If an empty string is passed in for a point name, the model defaults to
    using the composite-body frame.
  - an empty string can be passed as a deliberately empty string ("") or by
    omitting the argument entirely.  However, note that for the 4-argument
    method with 2 optional strings, it isn't possible to omit source_name
    and then provide the target_name; if one of the strings is missing, it
    will be processed as though the target-name has been omitted.
  - in all cases, the source-body information is provided before the
    target-body information, and the frame names are provided last.
  - The string arguments are left as pass-by-value to support the empty-string
    default. Passing by reference would then require a string.
********************************************************************************/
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
/*******************************************************************************/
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
/*******************************************************************************/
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
/*******************************************************************************/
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
/*******************************************************************************/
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
/*******************************************************************************/
const jeod::RefFrame *
Boresight::initialize_find_frame( const jeod::DynBody   & body,
                                  const std::string     & frame_name)
{
  const jeod::RefFrame * frame = nullptr;
  if (frame_name.empty()) {
    frame = &body.composite_body;
  } else {
    frame = body.find_vehicle_point(frame_name);
  }

  if (frame == nullptr) {
    CMLMessage::fail ( __FILE__, __LINE__,
      "Boresight initialization INVALID NAME:\n"
      "Could not find a vehicle point named ",frame_name," on vehicle ",
      body.name.get_name(),"\n");
  }
  return frame;
}


/********************************************************************************
update
Purpose: Updates the state if necessary
********************************************************************************/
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
  const double r_yz {MathUtils::vec_mag_yz(temp_rel_state.trans.position)};
  sight_angle = std::atan2( r_yz,
                            temp_rel_state.trans.position[0]);
  clock_angle = std::atan2( temp_rel_state.trans.position[2],
                            temp_rel_state.trans.position[1]);
  // Unit vector in the direction of target frame
  double unit_range[3];
  jeod::Vector3::normalize( temp_rel_state.trans.position,
                            unit_range);
  if (jeod::Vector3::vmag(unit_range) < 0.01) {
    unit_range[0] = std::copysign(1.0, temp_rel_state.trans.position[0]);
    unit_range[1] = std::copysign(0.0, temp_rel_state.trans.position[1]);
    unit_range[2] = std::copysign(0.0, temp_rel_state.trans.position[2]);
  }
  range_rate = jeod::Vector3::dot(temp_rel_state.trans.velocity,
                                  unit_range);

  // sin(sight_angle) = r_yz / range
  // if r_yz == +0 and x == +0, sin(sight_angle) == +0
  // if r_yz == +0 and x == -0, sin(sight_angle) == +0
  const double sin_sight_angle {MathUtils::divide_protected(r_yz,
                                                            range,
                                                            0.0,
                                                            false)};
  // cos(sight_angle) = x / range
  // if r_yz == +0 and x == +0, cos(sight_angle) == +1
  // if r_yz == +0 and x == -0, cos(sight_angle) == -1
  const double cos_sight_angle {MathUtils::divide_protected(temp_rel_state.trans.position[0],
                                                            range,
                                                            std::copysign(1.0, 
                                                                          temp_rel_state.trans.position[0]),
                                                            false)};
  // sin(clock_angle) = z / r_yz
  // if y == +0 and z == +0, sin(clock_angle == +0) == +0
  // if y == +0 and z == -0, sin(clock_angle == -0) == -0
  // if y == -0 and z == +0, sin(clock_angle == +pi) == +0
  // if y == -0 and z == -0, sin(clock_angle == -pi) == -0
  const double sin_clock_angle {MathUtils::divide_protected(temp_rel_state.trans.position[2],
                                                            r_yz,
                                                            std::copysign(0.0, 
                                                                          temp_rel_state.trans.position[2]),
                                                            false)};
  // cos(clock_angle) = y / r_yz
  // if y == +0 and z == +0, cos(clock_angle == +0) == +1
  // if y == +0 and z == -0, cos(clock_angle == -0) == -1
  // if y == -0 and z == +0, cos(clock_angle == +pi) == -1
  // if y == -0 and z == -0, cos(clock_angle == -pi) == +1
  const double cos_clock_angle {MathUtils::divide_protected(temp_rel_state.trans.position[1],
                                                            r_yz,
                                                            std::copysign(1.0, 
                                                                          temp_rel_state.trans.position[1]
                                                                          * temp_rel_state.trans.position[2]),
                                                            false)};

  // Unit vector in the direction of increasing clock angle
  const double unit_clock_angle[3] {0, 
                                    -sin_clock_angle,
                                    cos_clock_angle};

  // Unit vector in the direction of increasing sight angle
  const double unit_sight_angle[3] {-sin_sight_angle,
                                    cos_clock_angle * cos_sight_angle,
                                    sin_clock_angle * cos_sight_angle};
  
  // Compute angle rates in m/s
  const double sight_angle_rate_mps {jeod::Vector3::dot(temp_rel_state.trans.velocity,
                                                        unit_sight_angle)};
  const double clock_angle_rate_mps {jeod::Vector3::dot(temp_rel_state.trans.velocity,
                                                        unit_clock_angle)};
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

/*****************************************************************************
activate
Purpose: Switches the model on
******************************************************************************/
void
Boresight::activate()
{
  /* The pointers cannot be const because this model will handle
     subscriptions to the ref-frames to ensure that the frames are active */
  auto * mutable_source = const_cast<jeod::RefFrame *>(source);
  auto * mutable_target = const_cast<jeod::RefFrame *>(target);

  //  Ensure subscription to the RefFrame reference frames (this makes
  //  the DynManager compute their state)
  if (!frames_subscribed) {
    mutable_source->subscribe();
    mutable_target->subscribe();
    frames_subscribed = true;
  }
  active = true;
  update();
}

/*****************************************************************************
deactivate
Purpose: Switches the model off
******************************************************************************/
void Boresight::deactivate()
{
  /* The pointers cannot be const because this model will handle
     subscriptions to the ref-frames to ensure that the frames are active */
  auto * mutable_source = const_cast<jeod::RefFrame *>(source);
  auto * mutable_target = const_cast<jeod::RefFrame *>(target);

  /* unsubscribe to the RefFrame reference frames. This stops this
     method from requiring the DynManager to compute their state. */
  if (frames_subscribed) {
    mutable_source->unsubscribe();
    mutable_target->unsubscribe();
    frames_subscribed = false;
  }
  active = false;
}

/*****************************************************************************
assign_indices
Purpose: Check that user-provided array of axis indices is valid. If so,
assign those values to the axis_indices parameter. Otherwise, publish
a CMLMessage::error and do not alter the axis_indices parameter.
******************************************************************************/
void Boresight::assign_indices( AxisIndex axis_a,
                                AxisIndex axis_b,
                                AxisIndex axis_c)
{
  // Make into array and call primary implementation
  AxisIndex index_array[3] = {axis_a, axis_b, axis_c};
  assign_indices(index_array);
}
/*******************************************************************************/
void Boresight::assign_indices(AxisIndex axis_indices_[3])
{
  // Save the current state of axis_indices in case of failure
  AxisIndex old_axis_indices[3];
  old_axis_indices[0] = axis_indices[0];
  old_axis_indices[1] = axis_indices[1];
  old_axis_indices[2] = axis_indices[2];

  // Track whether X_AXIS or NEG_X_AXIS, Y_AXIS or NEG_Y_AXIS, and Z_AXIS or NEG_Z_AXIS
  // are present
  bool axis_exists[3] = {false, false, false};

  for (std::size_t i = 0; i < 3; ++i) {
    switch (axis_indices_[i]) {

      case X_AXIS:
        [[fallthrough]];

      case NEG_X_AXIS:
        axis_exists[0] = true;
        axis_indices[i] = axis_indices_[i];
        break;

      case Y_AXIS:
        [[fallthrough]];

      case NEG_Y_AXIS:
        axis_exists[1] = true;
        axis_indices[i] = axis_indices_[i];
        break;
        
      case Z_AXIS:
        [[fallthrough]];

      case NEG_Z_AXIS:
        axis_exists[2] = true;
        axis_indices[i] = axis_indices_[i];
        break;

      default:
        CMLMessage::error ( __FILE__, __LINE__,
          "Boresight axis index assignment INVALID INDEX:\n"
          "Could not assign index ",axis_indices_[i],
          " because index must be nonzero values\n"
          "between -3 and 3, inclusive.\n"
          "Disabling boresight.\n");
        axis_indices[0] = old_axis_indices[0];
        axis_indices[1] = old_axis_indices[1];
        axis_indices[2] = old_axis_indices[2];
        disable();
        return;

    }
  }

  if (!axis_exists[0] || !axis_exists[1] || !axis_exists[2]) {
    CMLMessage::error ( __FILE__, __LINE__,
        "Boresight axis index assignment MISSING INDEX:\n"
        "Could not assign axes because +-x, +/-y, or +/-z is missing.\n"
        "Disabling boresight.\n");
    axis_indices[0] = old_axis_indices[0];
    axis_indices[1] = old_axis_indices[1];
    axis_indices[2] = old_axis_indices[2];
    disable();
  }

}