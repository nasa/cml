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
PURPOSE: (The RcsJetGroup provides a convenient mechanism for grouping
  like-Rcs-jets together to give them identical behavioral configurations.
  In the C-based model on which this object is based, the RCSGENERIC model
  had several instances of RCS_MODEL that needed instantiating; this object
  represents a very similar concept to RCS_MODEL.)

LIBRARY DEPENDENCY:
   ((../src/rcs_group.cc))

PYTHON_MODULE: (cml)

PROGRAMMERS:
  (((Gary Turner) (OSR) (April 2017) (Antares)
       (initial object-oriented implementation))
  )
**********************************************************************/

#ifndef CML_RCS_GROUP_HH
#define CML_RCS_GROUP_HH

#include <vector>

namespace cml {

/*****************************************************************************
RcsGenericModel
Purpose:(Jet models)
*****************************************************************************/
class RcsJetGroup {
 protected:
  double consumption_epsilon{1.0e-12}; /* (--)
       value for comparing consumption-ratio sum against the value 1.
       The components should sum to 1 +/- consumption_epsilon. */
  const unsigned int & num_prop_components; /* (--)
       reference to the number of propulsion components as defined in
       RcsGeneric.*/

  bool  blow_down{false} ;      /* (--)
      Flag indicating if the thruster blow down model should be used for
      this module, Yes = use model */
 public:
  /****** Inputs ******/
  // Control flags:
  bool  propc_use_isp{false};      /* (--)
      Determines whether to use Isp or mass-flow for propellant consumption
      calculations. */

  // General inputs
  double signal_delay_time{0.0}; /* (s)  Delay time from command to start of actuation */
  double on_dead_time{0.0};    /* (s)
      Time from when the jet's motor is activated until the thrust is seen.*/
  double off_dead_time{0.0};    /* (s)
      Time from when the jet's motor is activated until the thrust starts
      to be reduced. */
  double build_up_time{0.0};    /* (s)  Time taken to build up to full thrust */
  double trail_off_time{0.0};   /* (s)  Time taken to trail off from full thrust */
  double min_on_time{0.0};     /* (s)  Min allowed time between command on and off */
  double min_off_time{0.0};    /* (s)
      Min allowed time between burn completion and new burn start */

  // Specialized inputs, not always needed:
  double mixture_ratio{0.0} ;   /* (--)
      (Ratio) of fuel to oxidizer: fuel/oxidizer.
      Used when RcsGeneric::num_prop_comp = 2 AND
                RcsGeneric::calc_flow_rate = true AND
                blow_down = false AND
                propc_use_isp = false */

  std::vector<double> isp_prop_comp_ratio; /* (--)
      Indicate the ratio (as percentage) of propellant consumption between
      the various propellant component when using ISP method
      Used when (num_prop_components > 1 AND propc_use_isp = true) */


  // Blowdown characteristics:
  std::vector<double> bd_force_coef;  /* (--)
      coefficients for blowdown force calc.
      Used only when blow_down set */
  std::vector<double> bd_isp_coef;   /* (--)
      coefficients for blowdown isp calc.
      Used only when blow_down set */
  double bd_pressure_limit{0.0}; /* (N/m2)
      limit below which blowdown jets stop functioning.
      Used only when blow_down set */

  /****** Work space ******/
  bool   buffer_flag{false} ;  /* (--)  Flag if buffering of commands is required */
  unsigned int buffer_on_size{0} ; /* (--)  buffer size for on commands */
  unsigned int buffer_off_size{0}; /* (--)  buffer size for off commands */
  double delay_time_on{0.0};  /* (s)
      The delay into an rcs cycle before a command is executed = Modulus of
      total_on_delay / cycle time, note this is NOT a user input */
  double delay_time_off{0.0}; /* (s)
      The delay into an rcs cycle before a command off is executed = Modulus
      of total_off_delay / cycle time, note this is NOT a user input */


  explicit RcsJetGroup( const unsigned int & num_prop_components_);
  RcsJetGroup (const RcsJetGroup& rhs) = delete;
  RcsJetGroup & operator = (const RcsJetGroup& rhs) = delete;
  void initialize (double time_step);
  void set_blow_down( bool blow_down_);
  bool get_blow_down() const {return blow_down;}
  unsigned int get_num_prop_components() const {return num_prop_components;}
};

} // namespace cml

#endif
