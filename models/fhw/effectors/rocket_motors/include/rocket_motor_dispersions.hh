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
   (Provide a mechanism for dispersing the values associated with position
    and attitude of a rocket motor.
    This typically represents errors introduced in machining.)

LIBRARY DEPENDENCIES:
   ((../src/rocket_motor_dispersions.cc))

PYTHON_MODULE: (cml)

PROGRAMMERS:
   (((Brenton Caughron, Gary Turner) (OSR) (May 2018) (Antares) (initial)))
 ******************************************************************************/

#ifndef CML_ROCKET_MOTOR_DISPERSIONS_HH
#define CML_ROCKET_MOTOR_DISPERSIONS_HH

namespace cml {

class RocketMotorDispersions {
public:
  double position_dispersion[3]{}; /* (m)   Dispersion in the position of the motor frame. */
  double motor_tolerance[3]{};     /* (rad) Dispersion in the attitude of the motor frame. */
  double tolerance_mag_threshold{1.0E-12}; /* (rad)
              Minimum operable magnitude of the vector motor_tolerance.
              If magnitude of motor_tolerance is less than this value,
              consequential dispersion in attitude will be ignored. */
  double T_dispersion_to_nominal[3][3]{{1.0, 0.0, 0.0},{0.0, 1.0, 0.0},{0.0, 0.0, 1.0}}; /* (--)
              Transformation matrix from the actual motor frame to the
              nominal motor frame; accounts for manufacturing tolerances. */

  RocketMotorDispersions() = default;
  virtual ~RocketMotorDispersions() = default;
  RocketMotorDispersions (const RocketMotorDispersions&) = delete;
  RocketMotorDispersions & operator = (const RocketMotorDispersions&) = delete;

  void apply_dispersions( double position[3],
                          double T_parent_to_motor[3][3]);
};

} // namespace cml

#endif
