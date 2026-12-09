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
  (Table lookup model for a special case where the dependent variable(s)
  represent angles and consequently may wrap around.  This table-type is
  restricted to a single independent variable but may still have multiple
  dependent angular variables)

ASSUMPTIONS:
  (All dependent variables are angles, and are either all degrees or all
  radians, no mixing.)

LIMITATIONS:
  (Limited to a single independent variable.  Interpolation across
  multiple wraps is not universally defined.)

 LIBRARY DEPENDENCY:
    ((../src/single_input_table_for_angles.cc)
    )

PYTHON_MODULE: (cml)

PROGRAMMERS:
  (((Gary Turner) (OSR) (August 2014) (New implementation for C++ models))
   ((Bingquan Wang) (OSR) (August 2014) (IV&V cleanup and refactored))
  )
*******************************************************************************/
#ifndef CML_SINGLE_INPUT_TABLE_FOR_ANGLES_HH
#define CML_SINGLE_INPUT_TABLE_FOR_ANGLES_HH

#include <cstddef>

#include "cml/models/utilities/table_interp_cpp/include/table_type_defs.hh"
#include "generic_single_input_table.hh"

namespace cml {

class SingleInputTableForAngles : public GenericSingleInputTable
{
 public:
  bool output_in_radians; /* (--)
       Flag indicating that the output data will be interpreted as radians.
       Set to false for degrees.  Default: true (radians). */
 protected:
  double half_circle; /* (--)
      Value of a half-circle in either radians or degrees, depending oni
      the setting output_in_radians. */
 public:
  explicit SingleInputTableForAngles( bool output_in_radians_ = true);
  SingleInputTableForAngles( double *dependent_variables,
                             size_t num_vars,
                             bool output_in_radians_ = true);
  explicit SingleInputTableForAngles( double & dependent_var,
                                      bool output_in_radians_ = true);
  explicit SingleInputTableForAngles( const DoublePtrVec & dependent_variables,
                                      bool output_in_radians_ = true);
  ~SingleInputTableForAngles() override = default;
  SingleInputTableForAngles (const SingleInputTableForAngles&) = delete;
  SingleInputTableForAngles& operator = (const SingleInputTableForAngles&) = delete;

  bool initialize() override;
 protected:
  bool generate_output() override;
  void bound_to_half_circle( double & angle) const;
};

} // namespace cml

#endif
