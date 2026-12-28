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

/*************************************************************
PURPOSE:
   (Provide default data for launch and landing sites.

LIBRARY DEPENDENCY:
   ((../src/range_default_data.cc))

PYTHON_MODULE: (cml)

PROGRAMMERS:

    ((Gary Turner) (Odyssey) (January 2015) (Antares) (Initial version)))

*************************************************************/

#ifndef CML_RANGE_DEFAULT_DATA_HH
#define CML_RANGE_DEFAULT_DATA_HH

#include "../../include/range_from_pfix_reference.hh"

namespace cml {

// TODO Nino Tarantino: this needs to be a single free function, not a class.
class RangeDefaultData
{
  public:
  RangeDefaultData() = default;
  virtual ~RangeDefaultData() = default;
  RangeDefaultData (const RangeDefaultData& rhs) = delete;
  RangeDefaultData& operator =  (const RangeDefaultData& rhs) = delete;

  void launch_pad_KSC_39B(RangeFromPfixReference & pad) const;
};

} // namespace cml

#endif
