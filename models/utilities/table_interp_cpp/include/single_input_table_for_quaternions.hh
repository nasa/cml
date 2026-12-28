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
  (Table lookup model for a special case where the dependent variables
  represent one quaternion sets.  This table has access to the
  spherical interpolation algorithm)

ASSUMPTIONS:
  (This table contains 4 dependent variables - a quaternion - and a single
  independent variable.)

LIMITATIONS:
  (Limited to a single independent variable.)

 LIBRARY DEPENDENCY:
    ((../src/single_input_table_for_quaternions.cc)
    )

PYTHON_MODULE: (cml)

PROGRAMMERS:
  (((Gary Turner) (OSR) (November 2017) (New implementation))
  )
*******************************************************************************/
#ifndef CML_SINGLE_INPUT_TABLE_FOR_QUATERNIONS_HH
#define CML_SINGLE_INPUT_TABLE_FOR_QUATERNIONS_HH

#include "cml/models/utilities/table_interp_cpp/include/table_type_defs.hh"
#include "jeod/models/utils/quaternion/include/quat.hh"

#include "generic_single_input_table.hh"
#include "quaternion_spherical_interpolator.hh"
#include <cstddef>

namespace cml {

class SingleInputTableForQuaternions : public GenericSingleInputTable
{
 protected:
  QuaternionSphericalInterpolator sph_interp; /* (--)
      Instance of the interpolator.*/
 public:
  SingleInputTableForQuaternions( ) = default;
  explicit SingleInputTableForQuaternions( jeod::Quaternion & quat);
  SingleInputTableForQuaternions( double *dependent_variables,
                                  size_t num_vars);
  explicit SingleInputTableForQuaternions(
                                    const DoublePtrVec & dependent_variables);
  ~SingleInputTableForQuaternions() override = default;
  SingleInputTableForQuaternions (const SingleInputTableForQuaternions&) = delete;
  SingleInputTableForQuaternions& operator = (
                                  const SingleInputTableForQuaternions&) = delete;

  bool initialize() override;

  void set_spherical_interp( bool new_flag) {
    sph_interp.use_spherical_interp = new_flag;
  }
  void set_epsilon_interp( double new_epsilon) {
    sph_interp.set_epsilon_interp(new_epsilon);
  }
  void set_epsilon_delta( double new_epsilon) {
    sph_interp.set_epsilon_delta(new_epsilon);
  }

 protected:
  bool generate_output() override;
};

} // namespace cml

#endif
