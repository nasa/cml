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
 PURPOSE: (Computes the simulation speed at regular intervals during
           execution to support identification of problem areas.)

 PYTHON_MODULE: (cml)

 PROGRAMMERS:
   (((Gary Turner) (OSR) (Sep 2022) (Antares) (initial)))
***********************************************************************/

#ifndef CML_SIM_SPEED_MONITOR_HH
#define CML_SIM_SPEED_MONITOR_HH

#include <chrono>

#include "cml/models/utilities/subscriptions/include/subscriptions.hh"
#include "cml/models/utilities/math_utils/include/math_utils.hh"

namespace cml {

class SimSpeedMonitor : public SubscriptionBase {
 protected:
  #ifndef SWIG
  std::chrono::steady_clock::time_point cycle_time;
  std::chrono::duration<double> delta_t{};
  #endif
 public:
  double sim_speed{};

  SimSpeedMonitor() = default;

  ~SimSpeedMonitor() override = default;

  SimSpeedMonitor (const SimSpeedMonitor&) = delete;
  SimSpeedMonitor& operator = (const SimSpeedMonitor&) = delete;

  // Note -- model is self-initializing, this gets called on the first pass
  // through calculate_rate(...)
  void initialize() override {
    cycle_time = std::chrono::steady_clock::now();
    SubscriptionBase::initialize();
  }

  // class methods are not callable from the input file.
  #ifndef SWIG
  double get_dt() const {return delta_t.count();}

  void calculate_rate(double sim_dt)
  {
    if (!active && sub_pending == 0) {
      return;
    }

    if (!initialized) {
      // first pass, record the current time but do not try to generate a speed
      // on this pass.
      initialize();
      return;
    }

    const std::chrono::steady_clock::time_point new_time =
                                               std::chrono::steady_clock::now();
    delta_t =
              std::chrono::duration_cast<std::chrono::duration<double> >
                                                    (new_time - cycle_time);
    cycle_time = new_time;
    sim_speed = MathUtils::divide_protected( sim_dt,
                                             delta_t.count(),
                                             0,
                                             false);
  }
  #endif
};

} // namespace cml

#endif
