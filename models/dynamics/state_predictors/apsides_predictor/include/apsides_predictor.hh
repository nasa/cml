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
   (Define the ApsidesPredictor class.
   (The ApsidesPredictor model provides a means for predicting the next apsis
   and time-to-apsis values.)

LIBRARY DEPENDENCIES:
   ((../src/apsides_predictor.cc))

PYTHON_MODULE: (cml)

PROGRAMMERS:
   (((Gary Turner) (OSR) (Oct 2014) (New implementation for Antares))
    ((Bingquan Wang) (OSR) (May 2017) (cleaned up the code per its IV&V code review))
   )
 ******************************************************************************/

#ifndef CML_APSIDES_PREDICTOR_HH
#define CML_APSIDES_PREDICTOR_HH

#include "cml/models/dynamics/state_descriptors/orb_elem_subset/include/orb_elem_subset.hh"
#include "cml/models/utilities/subscriptions/include/subscriptions.hh"

// Forward declarations
namespace jeod {
class RefFrameTrans;
class Planet;
}

namespace cml {

class ApsidesPredictor : public SubscriptionBase {

 public:
  enum NextApsisType{
    UNDEFINED = -1,
    APOAPSIS_NEXT_APSIS = 0,
    PERIAPSIS_NEXT_APSIS = 1,
    CIRCULAR_NO_APSIS = 2,
    HYPERBOLA_NO_APSIS = 3,
    PARABOLA_NO_APSIS = 4
  };
  // INPUT
  double small_tolerance{1.0e-13}; /* (--) small value check */
  double min_del_h{18520.0};       /* (m) 
    Difference b/w apoapsis and periapsis for orbit to be considered circular. */
 
  // OUTPUT
  double time_to_next_apsis{0.0};           /* (s)  time still to go */
  NextApsisType next_apsis_type{UNDEFINED}; /* (--) Identifier of the apo/peri apsis */

  double apoapsis_altitude{0.0};  /* (m) topocentric altitude at apoapsis */
  double periapsis_altitude{0.0}; /* (m) topocentric altitude at periapsis */

 private:
  OrbElemSubset orb_elem;   /* (--) Orbital elements used in the model */
  const double & equatorial_radius; /* (m) of the planet */

 public:
  ApsidesPredictor(const jeod::RefFrameTrans & inrtl_state,
                   const jeod::Planet & planet,
                   const double & grav_mu);
  ~ApsidesPredictor() override = default;
  ApsidesPredictor(const ApsidesPredictor&) = delete;
  ApsidesPredictor & operator = (const ApsidesPredictor&) = delete;

  void initialize() override;
  void update();

 protected:
  void activate() override;

 private:
  void compute_next_apsis();
};

} // namespace cml

#endif
