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
   (Provide a motor model including an interpolated thrust table.)

ASSUMPTIONS:
   ((If using the PropConsumptionMburn consumption type, assumes nothing else
     is drawing mass from the same body or string.))

LIBRARY DEPENDENCIES:
   ((../src/rocket_motor_table_thrust.cc))

PYTHON_MODULE: (cml)

PROGRAMMERS:
   (((Brenton Caughron, Gary Turner) (OSR) (May 2018) (Antares) (initial)))
 ******************************************************************************/
#ifndef CML_ROCKET_MOTOR_TABLE_THRUST_HH
#define CML_ROCKET_MOTOR_TABLE_THRUST_HH

#include <cstddef>
#include <vector>
#include "cml/models/dynamics/mass/dynamic_mass/include/dynamic_mass_group.hh"
#include "cml/models/dynamics/mass/dynamic_mass/include/dynamic_mass_body.hh"
#include "cml/models/dynamics/mass/dynamic_mass/include/dynamic_mass_string.hh"
#include "cml/models/dynamics/mass/dynamic_mass/include/dynamic_mass_body_properties.hh"
#include "cml/models/utilities/table_interp_cpp/include/table_lookup_set.hh"
#include "cml/models/utilities/table_interp_cpp/include/generic_multi_input_table.hh"
#include "cml/models/utilities/table_interp_cpp/include/table_independent_variable.hh"

#include "rocket_motor_basic.hh"

namespace cml {

class RocketMotor_TableThrust : public RocketMotor_Basic {
public:
  enum ConsumptionType {
    Undefined = -1,
    ConstantFlow = 0,
    PropConsumptionIsp = 1,
    PropConsumptionMdot = 2,
    PropConsumptionMburn = 3
  };

  double thrust_fraction{0.0}; /* (--) Current thrust divided by thrust_max. */

protected:
  double thrust_max{0.0};      /* (N)  Maximum possible output thrust contribution
                                  of this motor. */

  TableLookupSet           table_set;    /* (--) Interpolation tables manager.*/
  GenericMultiInputTable   thrust_table; /* (--) Thrust-values table. Values
                                                 assume units: N. */
  GenericMultiInputTable   isp_table;    /* (--) Specific-impulse-values table.
                                                 Values assume units: s */
  GenericMultiInputTable   mdot_table;   /* (--) Mass-loss-rate-values table.
                                                 Values assume units: kg/s */
  GenericMultiInputTable   mburn_table;  /* (--) Accumulated-mass-burned table.
                                                 Values assume units kg */
  TableIndependentVariable table_time;   /* (--) Time-points table. Values
                                                 assume units: s */

  double isp{0.0};             /* (s)  Current Specific Impulse. */
  double mburn{0.0};           /* (kg) Mass burned according to the mburn-table */
  double delta_mass{0.0};      /* (kg)
       Mass removed on any given frame. This value resets every cycle.
       This value is positive if the current record of consumable mass
       is larger than the table-driven record of how much mass should remain.
       Used only in the case of consumption_type = PropConsumptionBurn. */
  double elapsed_time{0.0};    /* (s) Time since the motor started. Used as
                                 independent variable for table lookup. */
  ConsumptionType consumption_type{Undefined}; /* (--)   Consumption-type enumeration */
  double prop_mass_init{0.0};  /* (kg)   Initial consumable mass. */
  static constexpr double grav_sea_level{9.80665}; /* (m/s2)
                                 Gravity at sea-level for Isp calc. */

  // The public constructors all call this protected constructor, which
  // eliminates the need to have four nearly-identical initialization lists.
  // The arguments are passed through to the generic RocketMotor_Basic()
  // constructor.
  RocketMotor_TableThrust(
                    DynamicMassGroup                   & mass_group_in,
                    DynamicMassBody                    * mass_body,
                    DynamicMassString                  * mass_string,
                    DynamicMassBodyPropertiesInterface & mass_properties,
                    const double                       & time,
                    const double                       * veh_cm_in,
                    bool                                 use_mass_string_in);
public:
  RocketMotor_TableThrust( DynamicMassBody & mass,
                           const double    & time,
                           const double    * veh_cm_in);
  RocketMotor_TableThrust( DynamicMassGroup & mass_group_in,
                           DynamicMassBody  & mass,
                           const double     & time,
                           const double     * veh_cm_in);
  RocketMotor_TableThrust( DynamicMassString & string,
                           const double      & time,
                           const double      * veh_cm_in);
  RocketMotor_TableThrust( DynamicMassGroup  & mass_group_in,
                           DynamicMassString & string,
                           const double      & time,
                           const double      * veh_cm_in);
  ~RocketMotor_TableThrust() override = default;
  RocketMotor_TableThrust (const RocketMotor_TableThrust&) = delete;
  RocketMotor_TableThrust & operator = (const RocketMotor_TableThrust&) = delete;

  void load_thrust_data(const double * data,
                        size_t num_elements);
  void load_thrust_data(const std::vector<double> & data);
  void load_isp_data(   const double * data,
                        size_t num_elements);
  void load_isp_data(   const std::vector<double> & data);
  void load_mdot_data(  const double * data,
                        size_t num_elements);
  void load_mdot_data(  const std::vector<double> & data);
  void load_mburn_data( const double * data,
                        size_t num_elements);
  void load_mburn_data( const std::vector<double> & data);
  void load_time_data(  const double * data,
                        size_t num_elements);
  void load_time_data(  const std::vector<double> & data);

  void initialize() override;
  void update() override;
  void set_consumption_type( ConsumptionType type_in);
  void shutdown_motor() override;

protected:
  void start_motor() override;
  void update_table();
  void compute_flow_rate_and_isp();
};

} // namespace cml

#endif
