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
Purpose:
  (Allow an arbitrary scalar state to be integrated by JEOD.)

Programmers:
  (((Brent Caughron) (OSR) (Sept. 2017) (IV&V code review)))
*******************************************************************************/

#include "../include/scalar_integrable_object.hh"
#include "er7_utils/integration/core/include/first_order_ode_integrator.hh"
#include "er7_utils/integration/core/include/integrable_object.hh"
#include "er7_utils/integration/core/include/integrator_constructor.hh"
#include "er7_utils/integration/core/include/integrator_result.hh"

namespace cml {

/*******************************************************************************
Constructor
*******************************************************************************/
ScalarIntegrableObject::ScalarIntegrableObject( double &value_in,
                                                double &derivative_in)
  :
  value(value_in),
  derivative(derivative_in)
{}

/*******************************************************************************
create_integrators
Purpose: (
 * Create the first order integrator for this IntegrableObject.
 * @param generator  Integrator constructor that creates the integrator.
 * @param controls   Integration controls that mediate the integrations.
 * @param time_if    Integrator time variable
 )
*******************************************************************************/
void ScalarIntegrableObject::create_integrators(
    const er7_utils::IntegratorConstructor &generator,
    er7_utils::IntegrationControls &controls,
    const er7_utils::TimeInterface &time_if)
{
  integrator.create_integrator(generator, controls);
  (void) time_if;
}

/*******************************************************************************
destroy_integrators
Purpose: (Unused, here just for framework purposes to be used by another model.)
*******************************************************************************/
void ScalarIntegrableObject::destroy_integrators()
{
  // Do nothing
}

/*******************************************************************************
reset_integrators
Purpose: (Resets the integrator.)
*******************************************************************************/
void ScalarIntegrableObject::reset_integrators()
{
  integrator.reset_integrator();
}

/*******************************************************************************
integrate
Purpose: (
 * Call the integrator to do its thing
 * @param[in]     dyn_dt        Dynamic time step, in dynamic time seconds.
 * @param[in]     target_stage  The stage of the integration process
 *                              that the integrator should try to attain.
 * @return The status (time advance, pass/fail status) of the integration.
   )
*******************************************************************************/
er7_utils::IntegratorResult ScalarIntegrableObject::integrate(
    double dyn_dt,
    unsigned int target_stage)
{
  return integrator.integrate(dyn_dt, target_stage, &derivative, &value);
}

} // namespace cml
