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

/************************** TRICK HEADER***************************************
PURPOSE:
(Define an generic IntegrableObject class for integrating 3-vectors)

REFERENCE:
(((JEOD Thermal-rider model thermal_integrable_object)))

Library dependencies:
((../src/vector3_integrable_object.cc))

PYTHON_MODULE: (cml)

PROGRAMMERS:
(((Gary Turner) (OSR) (October, 2015) (initial version)))
*******************************************************************************/

#ifndef CML_VECTOR3_INTEGRABLE_OBJECT_HH
#define CML_VECTOR3_INTEGRABLE_OBJECT_HH

#include "er7_utils/integration/core/include/integrable_object.hh"
#include "er7_utils/integration/core/include/integrator_result.hh"
#include "jeod/models/dynamics/dyn_body/include/dyn_body.hh"
#include "cml/models/utilities/subscriptions/include/subscriptions.hh"

#include "restartable_vector3_1st_order_integrator.hh"

namespace cml {

class Vector3IntegrableObject : public SubscriptionBase,
                                public er7_utils::IntegrableObject
{
  public:
    double variable[3] {}; /* (--) Arbitrary vector, but typically pos or vel. */
    double deriv[3] {};    /* (--) values of the derivatives (optional). */

  protected:
    const double * deriv_ptr {nullptr}; /* (--) pointer to the derivative (optional) */
    jeod::DynBody * dyn_body {nullptr}; /* (--)
          ptr to the dyn-body that will integrate this variable. */

  public:
    Vector3IntegrableObject();
    explicit Vector3IntegrableObject(jeod::DynBody & body_in);
    Vector3IntegrableObject(jeod::DynBody & body_in,
                            const double * deriv_ptr_in);
    Vector3IntegrableObject& operator = (const Vector3IntegrableObject& rhs) = delete;
    Vector3IntegrableObject(const Vector3IntegrableObject& rhs) = delete;

    ~Vector3IntegrableObject() override;

    void initialize() override;
  protected:
    void zero_arrays();
    void activate() override;
    void deactivate() override;
  public:

    // Required by IntegrableObject
    void create_integrators (
      const er7_utils::IntegratorConstructor & generator,
      er7_utils::IntegrationControls & controls,
      const er7_utils::TimeInterface & time_if) override;

    // Destroy the integrators.
    void destroy_integrators () override{integrator.destroy_integrator();}

    // Reset the integrators.
    void reset_integrators () override {integrator.reset_integrator();}

    // Propagate state.
    er7_utils::IntegratorResult integrate ( double dyn_dt,
                                                    unsigned int target_stage) override;


  private:

    // Member data
#ifndef SWIG
    RestartableVector3FirstOrderODEIntegrator integrator; //!< trick_units(--)
#endif
};

} // namespace cml

#endif
