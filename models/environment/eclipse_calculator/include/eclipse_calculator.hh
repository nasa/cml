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

/*******************************TRICK HEADER**********************************
PURPOSE: (Uses JEOD radiation pressure model components to generate an
          illumination fraction without executing the whole radiation
          pressure model.)

ASSUMPTION: (The vehicle is not partially eclipsed by Earth and the Moon at
             the same time)

LIBRARY DEPENDENCY:
   ((../src/eclipse_calculator.cc))

PYTHON_MODULE: (cml)

PROGRAMMERS:
  (((Gary Turner) (OSR) (August 2019) (Antares) (initial)))
*****************************************************************************/

#ifndef CML_ECLIPSE_CALCULATOR_HH
#define CML_ECLIPSE_CALCULATOR_HH

#include "jeod/models/interactions/radiation_pressure/include/radiation_source.hh"
#include "jeod/models/interactions/radiation_pressure/include/radiation_third_body.hh"
#include "cml/models/utilities/subscriptions/include/subscriptions.hh"

namespace jeod {
class DynManager;
class RefFrame;
}

namespace cml {

class EclipseCalculator : public SubscriptionBase
{
 protected:
  const double & time; /* (s)
     Reference to the dynamic time; this is used by the RadiationThirdBody
     update.*/
  jeod::DynManager & dyn_manager; /* (--)
      Reference to the dynamics manager / ephemeris manager.*/
  jeod::RefFrame & vehicle_frame; /* (--)
      Reference to the vehicle reference frame being tested for being in
      eclipse */

  jeod::RadiationSource sun; /* (--) Radiation source provider */
  jeod::RadiationThirdBody earth; /* (--) eclipsing body */
  jeod::RadiationThirdBody moon; /* (--) eclipsing body */

 public:
  double illum_factor{1.0}; /* (--)
      Output factor indicating the fraction of the solar disk currently
      visible by veh_struc_frame.*/


  EclipseCalculator(const double & time_,
                    jeod::DynManager & dyn_manager_,
                    jeod::RefFrame & vehicle_frame_);
  ~EclipseCalculator() override = default;
  EclipseCalculator (const EclipseCalculator& rhs) = delete;
  void operator = (const EclipseCalculator& rhs) = delete;

  void initialize() override;
  void update();
  void set_earth_shadow_geometry(jeod::RadiationThirdBody::ShadowGeometry new_sg) {
    earth.shadow_geometry = new_sg;
  }
  void set_moon_shadow_geometry(jeod::RadiationThirdBody::ShadowGeometry new_sg) {
    moon.shadow_geometry = new_sg;
  }

 protected:
  void activate() override;
  void deactivate() override;
};

} // namespace cml

#endif
