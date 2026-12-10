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
   (Defines the enumerations used by multiple classes within this model.)

PYTHON_MODULE: (cml)

PROGRAMMERS:
 (((Gary Turner) (OSR) (Jun 2023) (ANTARES)
   (New, based on GNC_PAR grok_duration_check and grok-violation models))
 )
*******************************************************************************/
#ifndef CML_CONSTRAINT_ENUM_HH
#define CML_CONSTRAINT_ENUM_HH

namespace cml {

/**
 * Enumerations used by the %Constraint Check model classes
 */
struct ConstraintEnum
{
  /**
   * %Constraint test violation criteria
   *
   * Note that not all options will be valid for the specific constraint type
   * being checked.
   */
  enum ViolationCondition {
    Undefined, /**< Uninitialized condition */
    EQ, /**< Equality */
    NEQ, /**< Inequality */
    GT, /**< Greater-than */
    GE, /**< Greater-than or equal-to */
    LT, /**< Less-than */
    LE, /**< Less-than or equal-to */
    In, /**< Inside a bounded interval or set */
    Out /**< Outside a bounded interval or set */
  };

  /**
   * Options for whether the lower and/or upper bound of an interval are
   * considered to be within the interval
   */
  enum IntervalBounds {
    ClosedClosed, /**< Lower and upper bounds are included in the interval */
    ClosedOpen, /**< Lower bound is included in the interval but the upper bound is not */
    OpenClosed, /**< Lower bound is not included in the interval but the upper bound is included */
    OpenOpen /**< Neither the lower bound nor the upper bound are included in the interval */
  };
};

} // namespace cml

#endif
