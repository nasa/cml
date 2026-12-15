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
    (Common typedefs used in Table Interpolation classes.)

 PYTHON_MODULE: (cml)

 PROGRAMMERS:
   (((Robert Phillips) (OSR) (May 2018) (Antares) (initial version))
   )
*******************************************************************************/
#ifndef CML_TABLE_TYPE_DEFS_HH
#define CML_TABLE_TYPE_DEFS_HH

#include <cstddef>
#include<vector>

namespace cml {

  using SizeVec = std::vector<size_t>;
  using DoubleVec = std::vector<double>;
  using DoublePtrVec = std::vector<double*>;

} // namespace cml

#endif
