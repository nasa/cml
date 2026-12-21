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
PURPOSE:
 (Provides an extension to WatchValuesDelay, extending the
  triggering capabilities)

PROGRAMMERS:
  (((Gary Turner) (OSR) (October 2023) (ANTARES)
   (Based on logic in DATA_COLLECTION_TRIGGER and DC_TRIGGER_PRIMAL,
    after stripping out the risky parts and picking up the existingi
    capabilities in CML))
  )
**********************************************************************/
#include "../include/event_trigger.hh"
#include <cmath>
#include <cstdlib>

namespace cml {

/*****************************************************************************
apply_function_modifier
Purpose:
  Take the incoming variable-value and apply the function-modifier
  prior to testing against the threshold reference-value
***************************************************************************/
void
EventTriggerBase::apply_function_modifier()
{
  switch (function_modifier) {
  case NoModification:
  default:
    break;
  case Absolute:
    variable_dbl = std::abs( variable_dbl);
    break;
  case Sine:
    variable_dbl = std::sin( variable_dbl);
    break;
  case Cosine:
    variable_dbl = std::cos( variable_dbl);
    break;
  case Tan:
    variable_dbl = std::tan( variable_dbl);
    break;
  case AbsSine:
    variable_dbl = std::abs( std::sin( variable_dbl));
    break;
  case AbsCosine:
    variable_dbl = std::abs( std::cos( variable_dbl));
    break;
  case AbsTan:
    variable_dbl = std::abs( std::tan( variable_dbl));
    break;
  }
}

/*****************************************************************************
has_conditional_reference
Purpose:
  Returns a simple flag indicating whether the trigger has a
  conditionally-assigned reference.
*****************************************************************************/
bool
EventTriggerBase::has_conditional_reference() const
{
  return ((comparison_logic == MAX_CONDITIONAL_FIRST) ||
          (comparison_logic == MIN_CONDITIONAL_FIRST) ||
          (comparison_logic == ABS_MAX_CONDITIONAL_FIRST) ||
          (comparison_logic == ABS_MIN_CONDITIONAL_FIRST) ||
          (comparison_logic == MAX_CONDITIONAL_LAST) ||
          (comparison_logic == MIN_CONDITIONAL_LAST) ||
          (comparison_logic == ABS_MAX_CONDITIONAL_LAST) ||
          (comparison_logic == ABS_MIN_CONDITIONAL_LAST));
}

/*****************************************************************************
has_managed_value_reference
Purpose:
  Returns a simple flag indicating whether the trigger has
  managed values of reference.  These should be multi-shot.
*****************************************************************************/
bool
EventTriggerBase::has_managed_value() const
{
  switch (comparison_logic) {
    case MAX_FIRST:
    case MIN_FIRST:
    case ABS_MAX_FIRST:
    case ABS_MIN_FIRST:
    case MAX_LAST:
    case MIN_LAST:
    case ABS_MAX_LAST:
    case ABS_MIN_LAST:
    case MAX_CONDITIONAL_FIRST:
    case MIN_CONDITIONAL_FIRST:
    case ABS_MAX_CONDITIONAL_FIRST:
    case ABS_MIN_CONDITIONAL_FIRST:
    case MAX_CONDITIONAL_LAST:
    case MIN_CONDITIONAL_LAST:
    case ABS_MAX_CONDITIONAL_LAST:
    case ABS_MIN_CONDITIONAL_LAST:
      return true;
    case Undefined:
    case EQ:
    case NE:
    case GT:
    case LT:
    case GE:
    case LE:
    case ABS_EQ:
    case ABS_GT:
    case ABS_GE:
    case ABS_LT:
    case ABS_LE:
    case OC:
    case Change:
    case Crossing:
      return false;
  }

  return false;
}

/*****************************************************************************
set_new_reference
Purpose:
  For events with a conditional reference, resets the reference when
  the overall event-set has met its conditions.
*****************************************************************************/
void
EventTriggerBase::set_new_reference()
{
  switch(comparison_logic) {
  case MAX_CONDITIONAL_FIRST:
  case MIN_CONDITIONAL_FIRST:
  case MAX_CONDITIONAL_LAST:
  case MIN_CONDITIONAL_LAST:
    reference_dbl = variable_dbl;
    break;
  case ABS_MAX_CONDITIONAL_FIRST:
  case ABS_MIN_CONDITIONAL_FIRST:
  case ABS_MAX_CONDITIONAL_LAST:
  case ABS_MIN_CONDITIONAL_LAST:
    reference_dbl = std::abs(variable_dbl);
    break;
  case Undefined:
  case EQ:
  case NE:
  case GT:
  case LT:
  case GE:
  case LE:
  case ABS_EQ:
  case ABS_GT:
  case ABS_GE:
  case ABS_LT:
  case ABS_LE:
  case OC:
  case Change:
  case Crossing:
  case MAX_FIRST:
  case MIN_FIRST:
  case ABS_MAX_FIRST:
  case ABS_MIN_FIRST:
  case MAX_LAST:
  case MIN_LAST:
  case ABS_MAX_LAST:
  case ABS_MIN_LAST:
  default:
    // No-op
    break;
  }
}

} // namespace cml
