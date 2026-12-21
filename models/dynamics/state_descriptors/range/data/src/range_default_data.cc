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

PROGRAMMERS:
    ((Gary Turner) (Odyssey) (January 2015) (Antares) (Initial version)))

*************************************************************/

#include "trick/constant.h"

#include "../../include/pfix_reference_point.hh"
#include "../../include/range_from_pfix_reference.hh"
#include "../include/range_default_data.hh"

#include <cmath>

namespace cml {

/*****************************************************************************
launch_pad_KSC_39B
Purpose:(Sets the launch pad to KSC 39B)
Reference:(Default KSC Pad Due East Range Reference.
           Launch Pad 39B Inputs - NSTS 08209 Vol 1 RevB Table 7.1)
*****************************************************************************/
void
RangeDefaultData::launch_pad_KSC_39B(
       RangeFromPfixReference & pad) const
{
  pad.reference_data.position_type = PfixReferencePoint::topodetic;
  pad.reference_data.longitude = -80.6207970 * DTR;
  pad.reference_data.latitude = 28.627213 * DTR;
  pad.reference_data.altitude = 0.0;

  pad.reference_data.direction_type = PfixReferencePoint::topodetic;
  pad.reference_data.azimuth = M_PI_2;
}

} // namespace cml
