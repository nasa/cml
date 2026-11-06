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

/******************************** TRICK HEADER *********************************
PURPOSE:
  (Define structure and function prototypes for counting the number of
  times some integer variable has specific values.)

LIBRARY DEPENDENCIES:
  ((cml/models/utilities/cml_message/src/cml_message.cc))

PROGRAMMERS:
  (
    ((Matthew Elmer, Gary Turner) (OSR) (Jun 2023)
      (Refactored content from GNC_PAR; Overhauled grok_bin_counter))
  )
*******************************************************************************/

#include <algorithm>
#include <cstddef>
#include <vector>
#include "../include/target_counter.hh"
#include "cml/models/utilities/cml_message/include/cml_message.hh"

/*****************************************************************************
Constructor
*****************************************************************************/
CML_TargetCounter::CML_TargetCounter()
  :
  ntarget(0),
  target_data(nullptr)
{}
/****************************************************************************/
CML_TargetCounter::CML_TargetCounter(
  const std::vector<int> & targets_)
  :
  CML_TargetCounter()
{
  set_data( targets_);
}
/****************************************************************************/
CML_TargetCounter::CML_TargetCounter(
  int limit_a,
  int limit_b)
  :
  CML_TargetCounter()
{
  set_data( limit_a, limit_b);
}

/*****************************************************************************
set_data
Purpose:
  Sets the target values for counting hits. Deletes all previous
  target values and counts for those targets.
Options:
 - Pass in a STL-vector of n target values
 - Pass in a C-style array of n target values
 - Pass in an upper limit and a lower limit; the model will assign a
   target value for every integer between the limits, including both limits.
*****************************************************************************/
void
CML_TargetCounter::set_data(const std::vector<int> & targets_)
{
  targets.clear();
  ntarget = 0;

  const size_t num_targets = targets_.size();
  // Sanity check for number of targets:
  if (num_targets == 0) {
    CMLMessage::error( __FILE__,__LINE__,
      "Cannot count onto fewer than 1 target.\n"
      "Target counter (",name,") cannot be used.\n");
    return;
  }

  // Resize to accommodate all of the members of targets_, but then check for
  // uniqueness, strip any that are duplicates, and resize again.
  targets.resize(num_targets);
  for (size_t i_src = 0; i_src < num_targets; ++i_src) {
    // Check for uniqueness:
    const int src = targets_[i_src];
    if (!does_val_exist(src)) {
      targets[ntarget].value = src;
      ntarget++;
    }
  }
  targets.resize(ntarget);
  target_data = targets.data();
}
/****************************************************************************/
void
CML_TargetCounter::set_data( int limit_a,
                             int limit_b)
{
  targets.clear();
  ntarget = 0;

  const int lower_limit = std::min( limit_a, limit_b);
  const int upper_limit = std::max( limit_a, limit_b);

  ntarget = static_cast<size_t>(upper_limit - lower_limit) + 1;
  targets.resize(ntarget);
  target_data = targets.data();
  for (size_t ii = 0; ii < ntarget; ++ii) {
    targets[ii].value = lower_limit + static_cast<int>(ii);
  }
}

/*****************************************************************************
insert
Purpose: Increments the count for the specific target.
*****************************************************************************/
void
CML_TargetCounter::insert(int value)
{
  auto it = std::find_if( targets.begin(), targets.end(),
                          [value](const CML_TargetCounterElement & target) {
                            return (target.value == value);}
                        );
  if (it != targets.end()) { (it->count)++;}
}

/*****************************************************************************
does_val_exist
Purpose: Checks whether the specified value is in the targets vector
*****************************************************************************/
bool
CML_TargetCounter::does_val_exist(int val) const
{
  return std::any_of( targets.begin(), targets.end(),
      [val](const auto & target_) {return (val == target_.value);});
}