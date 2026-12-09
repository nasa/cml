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
   (Provide an enhanced solid-motor model with multiple nozzles and
     optional flex effects..)

LIBRARY DEPENDENCIES:
   ((../src/rocket_motor_multi_nozzle.cc))

PYTHON_MODULE: (cml)

PROGRAMMERS:
   (((Brenton Caughron, Gary Turner) (OSR) (May 2018) (Antares)
          (initial, providing features dictated by requirements for
           CEV-LAS motors)))
 ******************************************************************************/

#ifndef CML_ROCKET_MOTOR_MULTI_NOZZLE_HH
#define CML_ROCKET_MOTOR_MULTI_NOZZLE_HH

#include "cml/models/dynamics/mass/dynamic_mass/include/dynamic_mass_group.hh"
#include "cml/models/dynamics/mass/dynamic_mass/include/dynamic_mass_body.hh"
#include "cml/models/dynamics/mass/dynamic_mass/include/dynamic_mass_string.hh"
#include "cml/models/dynamics/mass/dynamic_mass/include/dynamic_mass_body_properties.hh"
#include "rocket_motor_table_thrust.hh"
#include "rocket_motor_nozzle.hh"

#include <cstddef>
#include <vector>

namespace cml {

class RocketMotor_MultiNozzle : public RocketMotor_TableThrust {
protected:
  // external references
  const double & atmos_pressure; /* (N/m2) For back-pressure
                                           considerations */
  const double * motor_lin_flex{nullptr}; /* (m)    Linear flex perturbations,
                                                    3*num_noz in length */
  const double * motor_rot_flex{nullptr}; /* (rad)  Rotational flex perturbation,
                                                    3*num_noz in length */

public:
  bool table_is_net_thrust{false};   /* (--)
               Flag indicates that the data tables provided already account
               for cosine losses and other factors. In this case, the tabulated
               value represents the magnitude of the vector sum of the nozzle
               thrusts, not the sum of their vector magnitudes.
               Default: false. */
  bool compute_cosine_losses{false}; /* (--)
               Flag indicating whether to compute cosine losses by accumulating
               nozzle thrust vectors.
               Valid only in the case that table_is_net_thrust = true.
               If true, code will compute the public cosine_loss_scale_factor.
               If false, code will use the input value, which defaults to 1.0.
               Default: false. */
  bool   atm_press_adjust{false};    /* (--)
               Adjust the thrust based on the atmospheric pressure */
  double cosine_loss_scale_factor{1.0}; /* (--)
               A scale factor to convert from raw-thrust values (before cosine
               losses are included) to net-thrust values (including cosine
               losses).
               net-thrust = raw-thrust * scale-factor.
               Default 1.0. */

  // Output:
  double net_roll_torq{0.0};  /* (N*m) Roll torque */
  double thrust_vac[3]{};     /* (N)   Vacuum thrust vector. */
  double thrust_vac_mag{0.0}; /* (N)   Magnitude of vacuum thrust vector. */

protected:
  bool   using_flex{false}; /* (--) Factor in perturbations due to
                                    flex if true */
  double flex_threshold{1.0E-12}; /* (rad) Angle below which rotational flex
                                           perturbations are considered negligible.
                                           Default: 1.0E-12. */
  size_t num_flex_elements{0}; /* (--) Number of flex elements. This must be
                                       3x larger than the number of nozzles. It
                                       is passed in at initialization as a
                                       sanity check.*/
  std::vector<RocketMotorNozzle *> nozzles_ptr_vec; /* (--)
        Vector of pointers to nozzles used by this motor.*/
  size_t num_noz{0};             /* (--)  Number of nozzles on motor */

  // The public constructors all call this protected constructor, which
  // eliminates the need to have four nearly-identical initialization lists.
  // The first seven arguments are passed through to the generic 
  // RocketMotor_Basic constructor.
  RocketMotor_MultiNozzle(
                    DynamicMassGroup                   & mass_group_in,
                    DynamicMassBody                    * mass_body,
                    DynamicMassString                  * mass_string,
                    DynamicMassBodyPropertiesInterface & mass_properties,
                    const double                       & time,
                    const double                       * veh_cm_in,
                    bool                                 use_mass_string_in,
                    const double                       & atm_press);
public:
  RocketMotor_MultiNozzle( DynamicMassBody & mass,
                           const double    & time,
                           const double    & atm_press,
                           const double    * veh_cm_in);
  RocketMotor_MultiNozzle( DynamicMassGroup & mass_group_in,
                           DynamicMassBody  & mass,
                           const double     & time,
                           const double     & atm_press,
                           const double     * veh_cm_in);
  RocketMotor_MultiNozzle( DynamicMassString & string,
                           const double      & time,
                           const double      & atm_press,
                           const double      * veh_cm_in);
  RocketMotor_MultiNozzle( DynamicMassGroup  & mass_group_in,
                           DynamicMassString & string,
                           const double      & time,
                           const double      & atm_press,
                           const double      * veh_cm_in);
  ~RocketMotor_MultiNozzle() override = default;
  RocketMotor_MultiNozzle (const RocketMotor_MultiNozzle& rhs) = delete;
  RocketMotor_MultiNozzle & operator = (const RocketMotor_MultiNozzle& rhs) = delete;

  void add_nozzle( RocketMotorNozzle & nozzle);
  virtual void initialize(size_t num_flex_elements_in = 0,
                          const double * motor_lin_flex_in = nullptr,
                          const double * motor_rot_flex_in = nullptr);
  void force_initialize(size_t num_flex_elements_in = 0,
                        const double * motor_lin_flex_in = nullptr,
                        const double * motor_rot_flex_in = nullptr);
protected:
  virtual void initialize_nozzles();

public:
  void update() override;
  void shutdown_motor() override;

  void enable_flex();
  void disable_flex() { using_flex = false; }
  void set_flex_threshold(double new_threshold);

  size_t get_num_noz() const { return num_noz; }
};

} // namespace cml

#endif
