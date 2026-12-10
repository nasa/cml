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
  (Define the class MassBodyDetachImpulsive, the class used for detaching one
   JEOD MassBody object from its parent with a provided impulse.)

Assumptions and Limitations:
  ((Can only be used when the two bodies have been previously attached using
    MassPoint objects)

Library dependencies:
  ((../src/mass_body_detach_impulsive.cc))

PYTHON_MODULE: (cml)

Programmers:
  (((Gary Turner) (OSR) (July 2011) (TS21 contribution) (Initial version)))
  (((Jeff Semrau) (Hon) (July 2017) (Updates per code review)))

*******************************************************************************/

#ifndef CML_MASS_BODY_DETACH_IMPULSIVE_HH
#define CML_MASS_BODY_DETACH_IMPULSIVE_HH

#include "jeod/models/dynamics/body_action/include/body_action.hh"

#include <string>

namespace jeod {
class DynBody;
class DynManager;
class MassPoint;
}

namespace cml {

// Causes the subject body to detach from its parent with a specified impulse.
class MassBodyDetachImpulsive : public jeod::BodyAction {
  // Member data
  public:
    double impulse_magnitude{0.0}; /* (N*s)
      The impulse applied during the detach. */

    std::string subject_point_name; /* (--)
      The suffix of the name of the subject point. This must match the
      subject_point_name used in the JEOD BodyAttachAligned class. */

    std::string parent_point_name; /* (--)
      The suffix of the name of the point on the parent body.
      This must match the parent_point_name used in the
      JEOD BodyAttachAligned class. */

    double separation_speed{0.0}; /* (m/s)
      The delta-V from the bodies detaching specified by the user instead
      of being calculated in the apply_impulse() method. */

    bool sep_speed_spec_by_user{false}; /* (--)
      Flag used to determine if the delta-V is to be calculated (default), or
      is set by the user and the impulse should be calculated instead. */

  // Member functions
    // Default constructor.
    MassBodyDetachImpulsive () = default;

    // Destructor.
    ~MassBodyDetachImpulsive() override = default;

    MassBodyDetachImpulsive( const MassBodyDetachImpulsive& rhs) = delete;
    MassBodyDetachImpulsive & operator = ( const MassBodyDetachImpulsive&) = delete;

    // initialize: Initialize the initializer.
    void initialize (jeod::DynManager & dyn_manager) override;

    // apply: Detach the body from its parent body.
    void apply (jeod::DynManager & dyn_manager) override;

  protected:
    virtual void apply_impulse( jeod::DynBody     & dyn_body,
                                const std::string & mass_point_name);
};

} // namespace cml

#endif
