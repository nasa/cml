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

/********************************* TRICK HEADER *******************************
Purpose:
   (Specific implementation of the generic range computation for
   computation of range FROM a fixed reference location.)

Library Dependency:
   ((../src/range_from_pfix_reference.cc))

PYTHON_MODULE: (cml)

Programmers:
   (
    ((Gary Turner) (OSR)         (Sept 2014) (Initial version))
    ((Dan Jordan)  (Jacobs/JETS) (June 2017) (EM1 V&V cleanup))
   )

*******************************************************************************/

#ifndef CML_RANGE_FROM_PFIX_REFERENCE_HH
#define CML_RANGE_FROM_PFIX_REFERENCE_HH

#include "range_computation.hh"

namespace jeod {
class PlanetFixedPosition;
}

namespace cml {

class RangeFromPfixReference : public RangeComputation
{
 public:
  explicit RangeFromPfixReference(const jeod::PlanetFixedPosition & state_in);
  ~RangeFromPfixReference() override = default;
  RangeFromPfixReference(const RangeFromPfixReference& rhs) = delete;
  RangeFromPfixReference & operator = (const RangeFromPfixReference&) = delete;

  void set_reference_data() override;

 protected:
  void update_using_cartesian() override;
  void update_using_polar() override;
  void is_abstract() override {} // Makes this class instantiable
};

} // namespace cml

#endif
