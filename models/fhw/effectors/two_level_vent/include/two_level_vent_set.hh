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
PURPOSE: (Wrapper Header for defining and applying vent disturbances to candidate vehicle)

LIBRARY DEPENDENCY:
  (../src/two_level_vent_set.cc)
  (../src/two_level_vent.cc)

PROGRAMMERS:
  (((Suyog Benegalrao & Alexandre Masset) (JSC) (Jul 2025) (Antares) (initial version)))
 ************************************************************************/

#ifndef CML_TWO_LEVEL_VENT_SET_HH
#define CML_TWO_LEVEL_VENT_SET_HH

#include "cml/models/fhw/effectors/vent/include/vent_set.hh"

#include <random> /* need for std::mt19937 */

class TwoLevelVent;

class TwoLevelVentSet : public VentSet
{
  friend class TwoLevelVent;

    public:
	/* Randomization Variables */
    int rand_seed; /* (--)
        random seed used for vent duration and wait time randomization */

    protected:
    /* External Reference Mass */
    const double& vehicle_mass;    /* (kg) 
        mass of candidate vehicle */
    std::mt19937 gen; /* (--)
        random number generator for vent duration and wait time randomization */

    public:
    /* Constructor */
    TwoLevelVentSet( jeod::DynBody& dyn_body_,
                     const double& time);
    TwoLevelVentSet(size_t num_vents,
          jeod::DynBody & dyn_body_,
          const double & time);

    /* Methods */
    void initialize() override;
    TwoLevelVent * get_two_level_vent(size_t ii);
    
    /* Copy constructor, operator= deleted; class is not copyable. */
    TwoLevelVentSet(const TwoLevelVentSet&) = delete;
    TwoLevelVentSet& operator = (const TwoLevelVentSet&) = delete;

    protected:
    void deactivate() override;

};
#endif
