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
PURPOSE: (Generic vent model with mass depletion)

LIBRARY DEPENDENCY:
  (../src/vent.cc)

PYTHON_MODULE: (cml)

PROGRAMMERS:
  (((Daniel Ghan) (OSR) (Mar 2020) (Antares) (Initial version)))
************************************************************************/

#ifndef CML_VENT_HH
#define CML_VENT_HH

#include "cml/models/dynamics/mass/dynamic_mass/include/dynamic_mass_body.hh"

#include "simple_vent.hh"

namespace cml {

class Vent : public SimpleVent {
  friend class VentSet;
 protected:
  DynamicMassBody& tank; /* (--) Tank from which mass is depleted */

  double flowrate{0.0};       /* (kg/s) Default flowrate */
  double exhaust_speed{0.0};  /* (m/s) Speed of the exhaust plume; this is also the
                                  N*s of impulse imparted per kg vented */
  double prev_time{0.0};      /* (s) Used for calculating delta time */
  bool flowrate_set{false};     /* (--) Internal flag indicating that this vent has
              knowledge of the rate at which mass should be depeleted */
  bool exhaust_set{false};      /* (--) Internal flag indicating that this vent has
              knowledge of the speed at which mass is expelled */


 public:
  Vent(const double& dyn_time_in,
       DynamicMassBody& tank_in);
  ~Vent() override = default;
  Vent(const Vent&) = delete;
  Vent& operator= (const Vent&) = delete;

  void use_impulse_mode(bool mode = true) override;
  void set_force_magnitude(double force_, bool hold_impulse = false) override;
  void set_force_vector(double force_[3], bool hold_impulse = false) override;
  void set_flowrate( double flowrate_,
                     bool hold_exhaust = true) override;
  void set_exhaust_speed( double exhaust_speed_,
                          bool   hold_flowrate = true) override;

  double get_flowrate() const override { return flowrate; }
  double get_exhaust_speed() const override { return exhaust_speed; }
  bool flowrate_is_set() const override { return flowrate_set; }
  bool exhaust_speed_is_set() const override { return exhaust_set; }

  void unset_exhaust_speed() {exhaust_set = false;}
  void unset_flowrate() {flowrate_set = false;}

 protected:
  // Polymorphic override of SimpleVent implementation
  void set_force_internal() override;
  // Methods restricted so as to limit access to VentSet only
  void update() override;
  bool start_venting() override;
  void check_status() override;

  // Methods restricted because they are intended to be internal methods
  bool check_configuration() override;
  void set_exhaust_flowrate_from_force(bool hold_exhaust = true);
  void update_mass_demand() override;
  void stop_venting() override;
};

} // namespace cml

#endif
