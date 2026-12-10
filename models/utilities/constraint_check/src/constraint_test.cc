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

/*******************************************************************************
PURPOSE:
   (Defines specific constraint tests for checking a sim variable value against
    a domain specification and duration constraint.)

LIBRARY DEPENDENCIES:
  ((cml/models/utilities/cml_message/src/cml_message.cc))

PROGRAMMERS:
 (((Gary Turner) (OSR) (Jun 2023) (ANTARES)
   (New, based on GNC_PAR grok_duration_check and grok-violation models))
 )
*******************************************************************************/
#include "../include/constraint_enum.hh"
#include "../include/constraint_test.hh"
#include "cml/models/utilities/cml_message/include/cml_message.hh"
#include "cml/models/utilities/math_utils/include/math_utils.hh"

namespace cml {

/**
 * @note If the model has already been initialized, it will be re-initialized.
 */
void
ConstraintTest::set_violation_condition(
  ConstraintEnum::ViolationCondition cond)
{
  violation_condition = cond;
  if (initialized) {
    initialized = false;
    initialize();
  }
}

// Update the counter tracking the number of unique violations
void
ConstraintTest::count_violations()
{
  if (violation && !prev_violation) {
    ++violation_count;
  }
  prev_violation = violation;
}

// Check that the model configuration is valid for a threshold-based constraint test
void
ConstraintTest::initialize_threshold()
{
  if (violation_condition == ConstraintEnum::Undefined ||
      violation_condition == ConstraintEnum::In ||
      violation_condition == ConstraintEnum::Out) {
    message::error( __FILE__,__LINE__,
      "Cannot initialize a threshold constraint-test without a valid "
      "violation-condition.\n"
      "Defaulting to GT (greater than):\n"
      "  violation when variable > threshold.\n");
    violation_condition = ConstraintEnum::GT;
  }
  initialized = true;
}

// Check that the model configuration is valid for an interval-based constraint test
void
ConstraintTest::initialize_interval()
{
  if (violation_condition != ConstraintEnum::In &&
      violation_condition != ConstraintEnum::Out) {
    message::error( __FILE__,__LINE__,
      "Cannot initialize an interval constraint-test with a\n"
      "violation-condition of ",violation_condition,".\n"
      "Defaulting to In:\n"
      "  violation when variable is between lower_bound and upper_bound.\n");
    violation_condition = ConstraintEnum::In;
  }
  initialized = true;
}

// Check that the model configuration is valid for a value-set-based constraint test
void
ConstraintTest::initialize_val_set()
{
  if (violation_condition != ConstraintEnum::In &&
      violation_condition != ConstraintEnum::Out) {
    message::error( __FILE__,__LINE__,
      "Cannot initialize a value-set constraint-test with a\n"
      "violation-condition of ",violation_condition,".\n"
      "Defaulting to In:\n"
      "  violation when variable is one of values in values-list.\n");
    violation_condition = ConstraintEnum::In;
  }
  initialized = true;
}

// Set the gap_time_limit equal to the time_limit if it has not been set independently
void
ConstraintTestTimed::initialize_gap_time()
{
  if ( recover_quiet_violation &&
       !MathUtils::has_changed_from( gap_time_limit, 0.0)) {
    gap_time_limit = time_limit;
  }
}

/**
 * @details A numerical-violation will result in checking the current timestamp
 *          against that at the start of the numerical-violation to identify whether
 *          the numerical-violation has been persistent for sufficient time. The
 *          violation flag is set accordingly.
 *
 * @note (#violation = false) will be retained even if there is a
 *       numerical-violation until the persistence check has passed.
 *
 * @note The @ref violation flag will be set to false automatically if there is no
 *       numerical-violation; there is no comparable "retention" of a violated
 *       status for any sort of persistence.
 *
 * @note The @ref existing_numerical_violation flag does have a
 *       persistence check on it; it will mode down only after the gap-time
 *       requirement has been satisfied. A numerical violation that momentarily
 *       modes back into an acceptable range will not reset the violation-timer
 *       until this gap-time reset is reached.
 *
 * Example:
 * A constraint violation requires that the numerical-violation be persistent
 * for 3 counts, and cleared after 2 counts of numerical-satisfaction.
 *
 * | t | numerical-violation | violation | notes                            |
 * |---|---------------------|-----------|----------------------------------|
 * | 1 | present             | no        | lack of persistence              |
 * | 2 | present             | no        | lack of persistence              |
 * | 3 | present             | yes       | 3x persistent                    |
 * | 4 | present             | yes       | >3x persistent                   |
 * | 5 | absent              | no        | persistence timer not reset      |
 * | 6 | present             | yes       | >3x persistence (retained)       |
 * | 7 | absent              | no        | persistence timer not reset      |
 * | 8 | absent              | no        | persistence timer reset          |
 * | 9 | present             | no        | lack of persistence              |
 */
void
ConstraintTestTimed::update_timer( double delta_time)
{
  /* Note: using an incremental accumulation of delta-time rather than
   * differencing current-time from a start-time because we do not want
   * to count short gaps as violation-times, but may not want to reset the
   * violation-time clock if the gap is short.*/

  if (numerical_violation) {
    if (existing_numerical_violation) { // advance the timer
      violation_timer += delta_time;
      accumulated_violation_timer += delta_time;
      gap_timer = 0.0;
    }
    else { // new violation, start the violation-timer.
      existing_numerical_violation = true;
      violation_timer = delta_time;
      accumulated_violation_timer += delta_time;
    }

    violation = (violation_timer >= (time_limit - time_limit_tolerance));
  }

  else {
    violation = false;
    if (existing_numerical_violation) { // (but no active numerical-violation)
      // Relaxing from a previous numerical-violation, checking the gap-timer:
      if (checking_gap_timer) {
        gap_timer += delta_time;
      }
      /* If there is an "existing-numerical-violation" and gap-timer is not
         getting checked, this is the first cycle after the previous
         numerical-violation ended:*/
      else {
        // reset the gap-timer
        checking_gap_timer = true;
        gap_timer = delta_time;
      }

      /* if violation has been stopped long enough, reset the violation-
         persistence timer by resetting the existing_numerical_violation flag.*/
      if (gap_timer > (gap_time_limit - time_limit_tolerance)) {
        existing_numerical_violation = false;
        checking_gap_timer = false;
        violation_timer = 0.0;
      }
    }

    else { // no active violation; no recent violation.
      gap_timer += delta_time;
    }
  }
}

} // namespace cml
