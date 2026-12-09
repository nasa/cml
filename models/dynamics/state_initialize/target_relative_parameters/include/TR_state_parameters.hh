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
   (Provide the capability to transform between position/velocity
    vectors and a set of target relative parameters.)

LIBRARY DEPENDENCIES:
   (
    (../src/TR_state_parameters.cc)
   )

PROGRAMMERS:
   (
    ((Jeremy Rea) (NASA) (May 2017) (Initial implementation))
   )

PYTHON_MODULE: (cml)

NOTES:
  ((This implementation was the first of the two implementations so it gets the
  "primary" naming. It relies on setting the target point by alt/lat/lon
  specification whereas the alternative supports setting the target point by
  a 3-vector ... and does not require a planet-fixed position implementation
  to do the conversions.))
*******************************************************************************/
#ifndef CML_TR_STATE_PARAMETERS_HH
#define CML_TR_STATE_PARAMETERS_HH

#include "cml/models/dynamics/state_initialize/target_relative_parameters/include/TR_state_parameter_set.hh"
#include "jeod/models/environment/planet/include/planet.hh"
#include "jeod/models/utils/planet_fixed/planet_fixed_posn/include/planet_fixed_posn.hh"

#include "TR_state_param.hh"

namespace cml {

/*****************************************************************************
TargetRelative_StateParameter
Purpose:
  Main class handling the conversion between position and velocity
  3-vectors and target-relative state parameters.
*****************************************************************************/
class TargetRelative_StateParameter  : public TargetRelative_StateParam
{
  // Make CorrelatedStateDispersion a friend because it has to have accesss to
  // the pfix_position instance.  pfix_position has to be private to avoid the
  // problem of trying to auto-build a logging capability for the
  // self-referential pointers found at
  // pfix_position.planet[0].grav_body[0].planet[0].grav_body[0]. ...
 friend class CorrelatedStateDispersion;
 public:
  /* Input parameters */
  double  target_point_altitude{0.0};   /* (m)   Target geodetic altitude      */
  double  target_point_latitude{0.0};   /* (rad)   Target geodetic latitude      */
  double  target_point_longitude{0.0};  /* (rad)   Target longitude              */

  double  tolerance{1e-08};  /* (m)
    Convergence tolerance for geodetic altitude iteration */
  int     iter_limit{1000}; /* (--)
    Maximum iteration limit for geodetic altitude iteration */

 protected:
  jeod::PlanetFixedPosition  pfix_position;  /* (--)
    Planet-fixed position class, this is used to provide a convenient
    conversion from alt-lat-lon to Cartesian. */


 public:
  /* Constructor */
  TargetRelative_StateParameter() = default;

  /* Destructor */
  ~TargetRelative_StateParameter() override = default;

  /* Deleted copy constructor and copy assignment operator */
  TargetRelative_StateParameter (const TargetRelative_StateParameter&) = delete;
  TargetRelative_StateParameter & operator = (
                                 const TargetRelative_StateParameter&) = delete;

  /* Public Methods */
  void initialize( double ref_geodetic_altitude,
                   double ref_geodetic_latitude,
                   double ref_longitude);
  void initialize( const double R_Ref_PCPF[3] ) override;
  void set_planet( const jeod::Planet * planet_IN);

  void compute_params_from_vectors();
  void compute_params_from_vectors(
                 const double   (&R_PCPF)[3],
                 const double   (&V_wrt_PCI_PCPF)[3],
                 TR_ParameterSet & param_set);
  void compute_params_from_vectors_SWIG(
                 double R_PCPF[3],
                 double V_wrt_PCI_PCPF[3],
                 TR_ParameterSet & param_set);


  void compute_position_from_params( InputPosAngle input_theta_type);
  void compute_position_from_params( double        geodetic_altitude,
                                     double        theta_Rng_,
                                     double        theta_Rot_OR_phi,
                                     InputPosAngle input_theta_type,
                                     double        (&R_PCPF)[3]);
  void compute_position_from_params_SWIG( double        geodetic_altitude,
                                          double        theta_Rng_,
                                          double        theta_Rot_OR_phi,
                                          InputPosAngle input_theta_type,
                                          double        R_PCPF[3]);


 private:
  /* Private methods */
  bool initialize_check_config();
  void initialize_internal(const double R_Ref_PCPF[3]);
  double compute_position_magnitude();
};

} // namespace cml

#endif
