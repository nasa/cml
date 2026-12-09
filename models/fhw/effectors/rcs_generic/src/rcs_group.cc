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
PURPOSE: (The RcsJetGroup provides a convenient mechanism for grouping
  like-Rcs-jets together to give them identical behavioral configurations.
  In the C-based model on which this object is based, the RCSGENERIC model
  had several instances of RCS_MODEL that needed instantiating; this object
  represents a very similar concept to RCS_MODEL.)

LIBRARY DEPENDENCIES:
  ((cml/models/utilities/cml_message/src/cml_message.cc))

PROGRAMMERS:
  (((Gary Turner) (OSR) (April 2017) (Antares)
       (initial object-oriented implementation))
  )
**********************************************************************/

#include <algorithm>
#include <numeric>
#include <vector>
#include "../include/rcs_group.hh"
#include "cml/models/utilities/cml_message/include/cml_message.hh"
#include "cml/models/utilities/math_utils/include/math_utils.hh"

namespace cml {

/*****************************************************************************
Constructor
*****************************************************************************/
RcsJetGroup::RcsJetGroup(
  const unsigned int & num_prop_components_)
  :
  num_prop_components (num_prop_components_),
  isp_prop_comp_ratio(num_prop_components, 0.0)
{}



/*****************************************************************************
intialize
Purpose:()
*****************************************************************************/
void
RcsJetGroup::initialize(
    double time_step)
{
  /************************************************/
  /* Set up command buffers and initialize delays */
  /************************************************/
  /* total on delay is sum of signal delay and valve reaction time (dead_time) */
  const double total_on_delay = std::max(0.0, signal_delay_time + on_dead_time);
  /* total off delay is sum of signal delay and valve reaction time (dead_time) */
  const double total_off_delay = std::max(0.0, signal_delay_time + off_dead_time);

  // Check to see if a buffer is needed:
  // if on or off delays are equal or greater than one time_step, then
  // commands must be buffered
  buffer_flag = ((total_on_delay >=  time_step) ||
                 (total_off_delay >= time_step));

  // buffer size is the number of full time-steps necessary before a command
  // will be seen
  buffer_on_size  = static_cast<unsigned int>(
                        MathUtils::divide_protected( total_on_delay,
                                                     time_step,
                                                     0.0, true));
  buffer_off_size = static_cast<unsigned int>(
                        MathUtils::divide_protected( total_off_delay,
                                                     time_step,
                                                     0.0, true));

  /* delay time = remainder of last time_step before jet is turned on or off */
  delay_time_on = total_on_delay - buffer_on_size * time_step;
  delay_time_off = total_off_delay - buffer_off_size * time_step;


  // Check the propulsion consumption ratios for the case of isp-determined
  // usage.
  if (propc_use_isp) {
    if (num_prop_components > 1){ /* multi-propellant case */
      // Add up the values of isp_prop_comp_ratio.  It should come to 1.0
      const double sum_comp_ratio_ = std::accumulate(
        isp_prop_comp_ratio.begin(),
        isp_prop_comp_ratio.end(),
        0.0);

      // Protection against missing isp_prop_comp_ratio setting
      if( MathUtils::is_near_equal( sum_comp_ratio_, 0.0)){
        message::fail(
        __FILE__,__LINE__,"Incomplete configuration.\n",
        "Each model's 'isp_prop_comp_ratio' vector must be populated when\n"
        "using ISP for propellant consumption calculations.\n");
      }

      if (!MathUtils::is_near_equal( sum_comp_ratio_, 1.0) ) {
        message::warn(
        __FILE__,__LINE__,"Incorrect Configuration.\n",
        "When using isp for computing prop comsumption, the sum of the ratios\n"
        "of the propulsion components (isp_prop_comp_ratio) should equal 1.0\n"
        "It instead has value ", sum_comp_ratio_, "\n"
        "Normalizing the values to prevent incorrect propellant usage.\n");

        std::for_each(isp_prop_comp_ratio.begin(), isp_prop_comp_ratio.end(),
          [&sum_comp_ratio_](double& ratio){ratio /= sum_comp_ratio_;});
      }
      // Otherwise, the isp_prop_comp_ratio values are appropriately valued.
    }
    else {
      isp_prop_comp_ratio.at(0) = 1.0;
    }
  }
}

/*****************************************************************************
set_blow_down
Purpose:( if blow-down has been set, checks that there is only 1 component.)
*****************************************************************************/
void
RcsJetGroup::set_blow_down(
    bool blow_down_)
{

  if (blow_down_ && num_prop_components != 1) {
    message::error(
    __FILE__,__LINE__,"Invalid setting.\n",
    "Cannot use blowdown on other than a mono-propellant\n"
    "There are ", num_prop_components, " propulsion components\n");
    return;
  }
  blow_down = blow_down_;
}

} // namespace cml
