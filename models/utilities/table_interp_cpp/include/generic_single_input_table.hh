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
    ( Provide a simplified form of GenericMultiInputTable for the simple
      case of using only one independent variable.
      This simplifies the form of the method generate_base_values() and
      generate_output.)

 LIBRARY DEPENDENCY:
    ((../src/generic_single_input_table.cc)
    )

 PYTHON_MODULE: (cml)

 PROGRAMMERS:
   (((Gary Turner) (OSR) (May 2023) (Antares) (initial version))
   )
*******************************************************************************/

#ifndef CML_GENERIC_SINGLE_INPUT_TABLE_HH
#define CML_GENERIC_SINGLE_INPUT_TABLE_HH


#include "generic_multi_input_table.hh"

namespace cml {

class GenericSingleInputTable : public GenericMultiInputTable
{
 friend class SingleInputTableVarDeriv;
 public:
  bool initialize() override;
  // use the same constructors as the parent class.
  using GenericMultiInputTable::GenericMultiInputTable;
  GenericSingleInputTable (const GenericSingleInputTable&) = delete;
  GenericSingleInputTable& operator = (const GenericSingleInputTable&) = delete;
 protected:
  void generate_base_values() override;
  bool generate_output() override;
};

} // namespace cml

#endif
