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

/*******************************TRICK HEADER***********************************
 PURPOSE:
    ( Provide a coupled interpolation algorithm for a variable and its
      derivative. The variable is fit to a cubic polynomial such that its
      value and that of its derivative are continuous at both ends of the
      interval -- a linear interpolation does not provide continuity in
      the deriviative at the end of the interval.
      The derivative value is computed fom the derivative of the same
      cubic polynomial so also depends on the values of the data for the
      base-variable.)

 LIBRARY DEPENDENCY:
    ((../src/single_input_table_var_with_deriv.cc)
    )

 PYTHON_MODULE: (cml)

 PROGRAMMERS:
   (((Gary Turner) (OSR) (May 2023) (Antares) (initial version))
   )
*******************************************************************************/
#ifndef CML_SINGLE_INPUT_TABLE_VAR_WITH_DERIV_HH
#define CML_SINGLE_INPUT_TABLE_VAR_WITH_DERIV_HH


#include "cml/models/utilities/table_interp_cpp/include/table_type_defs.hh"
#include "generic_single_input_table.hh"
#include <cstddef>

namespace cml {

class SingleInputTableVarDeriv : public GenericSingleInputTable
{
 public:
// SWIG doesn't respect deleted copy constructors or assignment operators if you
// include an instance of a class you're inheriting from as a member variable
// without this guard.
#ifdef SWIG
%immutable;
#endif
  GenericSingleInputTable  derivs; /* (--)
    A parallel instance of GenericSingleInputTable used to manage the data
    for the first-derivative variable.*/
#ifdef SWIG
%mutable;
#endif
  bool omit_derivative_vals {false}; /* (--)
    Flag indicating whether this dual-data table is to be used to populate
    the first-derivative variables as well as the zeroth-derivative
    variables. Default: false (populate both)*/
  bool use_linear_interpolation {false}; /* (--)
    Flag indicating that simple linear interpolation should be used for
    both the zeroth-derivative and first-derivative (if
    populate_derivative_vals) variables, independent of each other.
    This effectively reverts the model to being two independent instances of
    GenericSingleInputTable.*/


  // Constructors -- inherit everything fom GenericSingleInputTable
  // (from GenericMultiInputTable) and add more:
  // Note -- if using the ones from GenericSingleInputTable, the member
  // derivs will be constructed using the default GenericSingleInputTable
  // constructor; the new constructors provide construction values to derivs.
  using GenericSingleInputTable::GenericSingleInputTable;
  SingleInputTableVarDeriv() = default;
  SingleInputTableVarDeriv( double *dependent_variables,
                            double *dependent_variables_derivs,
                            size_t num_vars);
  SingleInputTableVarDeriv( double & dependent_variable,
                            double & dependent_variable_derivs);
  SingleInputTableVarDeriv( const DoublePtrVec & dependent_variables,
                            const DoublePtrVec & dependent_variables_deriv);
  SingleInputTableVarDeriv (const SingleInputTableVarDeriv&) = delete;
  SingleInputTableVarDeriv& operator = (const SingleInputTableVarDeriv&) = delete;

  bool initialize() override;
  protected:
  bool generate_output() override;
};

} // namespace cml

#endif
