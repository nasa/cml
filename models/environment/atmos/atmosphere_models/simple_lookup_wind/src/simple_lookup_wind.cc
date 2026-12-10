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
PURPOSE: (Provide a simple table-lookup capability for winds)

LIBRARY DEPENDENCIES:
  ((cml/models/utilities/cml_message/src/cml_message.cc))

PROGRAMMERS:
  (((Gary Turner) (OSR) (July 2018) (Antares) (initial))
   ((Brian Birmingham) (OSR) (July 2022) (Antares) (wind angle)))  
**********************************************************************/
#include <cmath>
#include <cstddef>
#include <vector>

#include "cml/models/utilities/cml_message/include/cml_message.hh"
#include "cml/models/utilities/math_utils/include/math_utils.hh"
#include "cml/models/utilities/subscriptions/include/subscriptions.hh"
#include "jeod/models/utils/math/include/vector3.hh"
#include "../include/simple_lookup_wind.hh"

namespace cml {

/*****************************************************************************
Constructor
*****************************************************************************/
SimpleLookupWind::SimpleLookupWind()
  :
  altitude_table(altitude_placeholder),
  wind_blowing_from_table(wind_blowing_from),
  wind_magnitude_table(wind_magnitude_horizontal),
  wind_vertical_up_table(wind_vertical_up)
{}

/*****************************************************************************
initialize
Purpose:(Initializes the model)
*****************************************************************************/
void
SimpleLookupWind::initialize()
{
  if (initialized) {
    return;
  }

  // Split based on which set of tables to use.
  if (wind_components_specified) {
    // component_table_set configured with the load_data command; should have
    // already been run.
    component_table_set.initialize();
    component_table_set.subscribe();
  }
  else {
    dir_mag_table_set.add_independent_variable(altitude_table);

    dir_mag_table_set.add_table(wind_blowing_from_table);
    dir_mag_table_set.associate_table_and_independent();

    dir_mag_table_set.add_table(wind_magnitude_table);
    dir_mag_table_set.associate_table_and_independent();

    if (include_vertical_component) {
      dir_mag_table_set.add_table(wind_vertical_up_table);
      dir_mag_table_set.associate_table_and_independent();
    }
    dir_mag_table_set.initialize();
    dir_mag_table_set.subscribe();
  }

  SubscriptionBase::initialize();
}

/*****************************************************************************
update
Purpose:(Main executive.  Executes the table-lookup and converts to desired
           outputs.
         The no-argument version assumes that the reference to altitude in
           the table-sets has been set to an external variable.
         The 1-argument version assumes that the reference to altitude in
           the table-sets has been set to the internal altitude_placeholder
           variable; this implementation allows the model to apply the
           specified data tables to multiple independent altitudes)
*****************************************************************************/
void
SimpleLookupWind::update(double altitude)
{
  if (!active) {
    return;
  }

  // Make a copy of the argument; this is the variable that the table-lookups
  // will use as an input.
  altitude_placeholder = altitude;

  if (wind_components_specified) {
    // generate the 2 horizontal components of the wind and
    // (if applicable) the vertical component
    component_table_set.update();
    // the wind_blowing_to angle can be represented as arctan( u / v ),
    //     where v is the south-to-north direction 
    //     and u is the west-to-east direction
    // atan2 can handle either argument equal 0.  Not both
    if (MathUtils::is_near_equal(wind_component[0], 0.0) && MathUtils::is_near_equal(wind_component[1], 0.0)) {
      if (!wind_blowing_from_warning) {
        message::warn(__FILE__, __LINE__, "Undefined arctan calculation\n", 
          "Wind angle undefined with u & v components = 0. Setting wind_blowing_from = 0.0. Quieting Warnings...");
         wind_blowing_from_warning = true;
      }
      wind_blowing_from = 0.0;
    } else {
      wind_blowing_from = M_PI + std::atan2( wind_component[1], wind_component[0]);
    }
    wind_magnitude = jeod::Vector3::vmag(wind_component);
  }
  else {
    // generate the direction and magnitude of the horizontal wind and
    // (if applicable) the vertical wind component
    dir_mag_table_set.update();

    // Translate into component form (NED).
    wind_component[0] = -wind_magnitude_horizontal * std::cos(wind_blowing_from);
    wind_component[1] = -wind_magnitude_horizontal * std::sin(wind_blowing_from);
    wind_component[2] = -wind_vertical_up;
    if (include_vertical_component) {
      wind_magnitude = jeod::Vector3::vmag(wind_component);
    }
    else {
      wind_magnitude = wind_magnitude_horizontal;
    }
  }
}

/*****************************************************************************
assign_component_data
Purpose:(A helper function to be called from the input file to help with
         loading data defined in the input file.  Note that the independent
         variable reference is protected, so this cannot be assigned from
         the input file directly.)
*****************************************************************************/
void
SimpleLookupWind::assign_component_data(
    const double * data_array,
    size_t         num_components,
    size_t         num_elem_per_component)
{
  component_table_set.load_independent_data( altitude_placeholder,
                                             data_array,
                                             num_elem_per_component);
  if (num_components > 2) {
    if (num_components > 3) {
      message::error(
        __FILE__,__LINE__,"Invalid request\n",
        "Call made to assign component data to ", num_components, " dependent variables.\n"
        "This model can only handle 3 components -- the 3 axes of the\n"
        "wind velocity vector.\n"
        "Changing num_components to 3.\n");
      num_components = 3;
    }
    include_vertical_component = true;
  }

  component_table_set.load_dependent_data( wind_component,
                                           num_components,
                                           data_array+num_elem_per_component,
                                           num_elem_per_component);
  wind_components_specified = true;
}

/*****************************************************************************
assign_dir_mag_data
Purpose:(A helper function to be called from the input file to help with
         loading data defined in the input file.  Note that the dependent
         data requires use of STL-vectors, so this cannot be assigned from
         the input file directly.)
*****************************************************************************/
void
SimpleLookupWind::assign_dir_mag_data(
    const double * data_array,
    size_t         num_elem_per_variable)
{
  altitude_table.load_data(
                data_array,
                num_elem_per_variable);
  const std::vector<size_t> dim_list {1, num_elem_per_variable};
  wind_blowing_from_table.load_data(
                data_array+num_elem_per_variable,
                dim_list);
  wind_magnitude_table.load_data(
                data_array+2*num_elem_per_variable,
                dim_list);
  wind_components_specified = false;
}

/*****************************************************************************
assign_dir_mag_vert_data
Purpose:(A helper function to be called from the input file to help with
         loading data defined in the input file.  Note that the dependent
         data requires use of STL-vectors, so this cannot be assigned from
         the input file directly.)
*****************************************************************************/
void
SimpleLookupWind::assign_dir_mag_vert_data(
    const double * data_array,
    size_t         num_elem_per_variable)
{
  assign_dir_mag_data(data_array, num_elem_per_variable);

  include_vertical_component = true;
  const std::vector<size_t> dim_list {1, num_elem_per_variable};
  wind_vertical_up_table.load_data(
              data_array+3*num_elem_per_variable,
              dim_list);
}

} // namespace cml
