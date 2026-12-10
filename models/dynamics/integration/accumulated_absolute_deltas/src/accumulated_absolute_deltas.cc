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
PURPOSE: (Provides an accumulation of an integrated value, accumulating
          the absolute value of that variable rather than the variable
          itself.  This gives the total change rather than the net change
          -- which can be easily obtained from the variable itself.)

LIBRARY DEPENDENCIES:
  ((cml/models/utilities/cml_message/src/cml_message.cc))

PROGRAMMERS:
  (((Gary Turner) (OSR) (Apr 2017) (Antares) (new)))
**********************************************************************/

#include <cmath>

#include "../include/accumulated_absolute_deltas.hh"
#include "cml/models/utilities/cml_message/include/cml_message.hh"
#include "cml/models/utilities/subscriptions/include/subscriptions.hh"

namespace cml {

/*****************************************************************************
Constructor
*****************************************************************************/
AccumulatedAbsoluteDeltas::AccumulatedAbsoluteDeltas(
     const double * variable_,
     const unsigned int size_)
    :
    variable(variable_),
    size(size_)
{
  subscribe_name = "AccumulatedAbsoluteDeltas:";

  if (variable == nullptr) {
    message::fail(
    __FILE__,__LINE__,"Invalid construction\n",
    "The variable being accumulated in NULL.\n");
  }
  if (size == 0) {
    message::fail(
    __FILE__,__LINE__,"Invalid construction\n",
    "The size of the array must be positive.\n"
    "For a scalar, use size = 1.\n");
  }

  accumulated_deltas = new double[size];
  old_variable = new double[size];
}

/*****************************************************************************
destructor
*****************************************************************************/
AccumulatedAbsoluteDeltas::~AccumulatedAbsoluteDeltas()
{
  delete[] old_variable;
  delete[] accumulated_deltas;
}

/*****************************************************************************
initialize
Purpose:(Initializes the old-variable data)
*****************************************************************************/
void
AccumulatedAbsoluteDeltas::initialize()
{
  if (!enabled) {
    return;
  }

  reset();
  SubscriptionBase::initialize();
}


/*****************************************************************************
activate
Purpose:(activates the model)
*****************************************************************************/
void
AccumulatedAbsoluteDeltas::activate()
{
  active = true;
  reset();
}


/*****************************************************************************
reset
Purpose:(resets the accumulated value and the starting values)
*****************************************************************************/
void
AccumulatedAbsoluteDeltas::reset()
{
  for (unsigned int  ii = 0; ii < size; ++ii) {
    old_variable[ii] = variable[ii];
    accumulated_deltas[ii] = 0.0;
  }
}

/*****************************************************************************
update
Purpose:(accumulates the deltas since the last update.)
*****************************************************************************/
void
AccumulatedAbsoluteDeltas::update()
{
  if (!active) {
    return;
  }
  for (unsigned int ii = 0; ii < size; ++ii) {
    accumulated_deltas[ii] += std::abs( variable[ii] - old_variable[ii]);
    old_variable[ii] = variable[ii];
  }
}

} // namespace cml
