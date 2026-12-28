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

/********************************* TRICK HEADER *******************************
PURPOSE:
   (Class that manages generation of a vehicle state relative to the
    atmosphere through which it is moving.)

REFERENCES:
    (((SES II) (atmos_relative_state function) (position_att.c))
     ((SES) (Parameters of Motion function) (POM.f))
     ((SORT) (Where At function) (WHEREAT.f)))

LIBRARY DEPENDENCY:
    ((../src/atmos_relative_state.cc))

PYTHON_MODULE: (cml)

PROGRAMMERS:
    (((Gavin Mendeck) (NASA) (May 2005) (ARES) (Initial implementation as pom))
     ((Edgar Medina) (NASA) (June 2005) (ARES)
         (Changed name and updated function))
     ((Jeremy Rea) (NASA) (August 2005) (ARES)
         (Added total angle of attack computation))
     ((Robert Gay) (NASA-JSC) (Jan 2006) (ARES)
         (Added general atmos params for data collection))
     ((Jeremy Rea) (NASA) (01/08) (ANTARES)
         (RDLaa10259: Add Reynolds number computation))
     ((Debbie Merritt) (NASA) (07/08) (ANTARES)
         (add qalpha, qbeta, qalpha_total computation))
     ((Carl Merry) (USA) (08/08) (ANTARES) (Added aero load computations)))
     ((Gary Turner) (OSR) (Feb 15) (ANTARES)
         (Conversion to C++ and interface to planet-rel-state.)))
****************************************************************************** */

#ifndef CML_ATMOS_RELATIVE_STATE_HH
#define CML_ATMOS_RELATIVE_STATE_HH

#include "cml/models/utilities/subscriptions/include/subscriptions.hh"

namespace jeod {
class DynBody;
}

namespace cml {

class AtmosphereExecInterface;
class AtmosExecOutput;
class ExtendedPlanetaryDerivedState;

class AtmosRelativeState : public SubscriptionBase
{
 public:
  bool warn_on_v_parallel_r{true}; /* (--)
        Indicates whether to warn on condition where velocity and radial
        vectors are parallel.*/
  bool terminate_on_nan_euler{false}; /* (--)
        Determines the recovery action following invalid computation
        of euler angles.
        True: terminate.  False: set them to 0 and continue.
        Default: false.*/

  // Velocity vectors and magnitudes
  double free_stream_vel_mag{0.0};    /* (m/s) Magnitude of free-stream velocity */
  double free_stream_vel[3]{};     /* (m/s) Free-stream velocity (inertial) */
  double free_stream_vel_unit[3]{};/* (--)  unit-vector of free_stream_vel */
  double free_stream_td_vel[3]{};  /* (m/s) Free-stream topodetic velocity
                                            vector */
  double free_stream_body_vel[3]{};/* (m/s) Free-stream velocity in body frame */

  // Velocity angles and aerodynamic angles
  double free_stream_flight_path{0.0};/* (rad) Free stream flight path angle */
  double free_stream_azimuth{0.0};    /* (rad) Free stream azimuth */
  double angle_of_attack{0.0};        /* (rad) Angle of attack */
  double angle_of_sideslip{0.0};      /* (rad) Angle of sideslip */
  double bank_angle{0.0};             /* (rad) Bank angle (aerodynamic roll) */
  double total_angle_of_attack{0.0};  /* (rad) Total angle of attack */
  double phi_roll{0.0};               /* (rad) Angle from Z-body to wind vel in
                                               body YZ */

  // Other aerodynamic parameters
  double mach_number{0.0};      /*   (--) Mach number */
  double dynamic_pressure{0.0}; /* (N/m2) Dynamic pressure */
  double drag_accel{0.0};       /* (m/s2) Drag acceleration */
  double side_accel{0.0};       /* (m/s2) Side acceleration */
  double lift_accel{0.0};       /* (m/s2) Lift acceleration */
  double sensed_accel_mag{0.0}; /* (m/s2) Magnitude of the sensed acceleration */

  // Alternate computations
  double angle_of_attack_alt{0.0};   /* (rad) Alternate angle of attack computation */
  double angle_of_sideslip_alt{0.0}; /* (rad) Alternate sideslip angle computation */
  double total_angle_of_attack_alt{0.0}; /* (rad) Alternate total angle of attack
                                           computation */
  double phi_roll_alt{0.0};          /* (rad) Angle from Z-body to wind vel in
                                       body YZ */

  // Transformation matrices
  double T_inrtl_traj[3][3]{}; /* (--) Inertial-to-trajectory transformation */
  double T_traj_body[3][3]{};  /* (--) Trajectory-to-body transformation */
  double T_traj_wind[3][3]{};  /* (--) Trajectory-to-wind transformation */
  double T_inrtl_wind[3][3]{}; /* (--) Inertial-to-wind transformation */
  double T_wind_stab[3][3]{};  /* (--) Wind-to-stability transformation */
  double T_inrtl_stab[3][3]{}; /* (--) Inertial-to-stability transformation */

  // General Atmospheric Params
  double reynolds_number{0.0};    /* (--) Reynolds number */

  // Atmospheric load terms
  double qalpha_total{0.0};        /* (N*rad/m2)  Aerodynamic load due to
                                           total angle of attack */
  double qalpha_total_psfdeg{0.0}; /* (lbf*degree/ft2) Aerodynamic load due to
                                             total angle of attack in
                                             (lb-force * degree) / (ft^2) */
  double qalpha{0.0};              /* (N*rad/m2) Aerodynamic load due to
                                          angle of attack */
  double qbeta{0.0};               /* (N*rad/m2) Aerodynamic load due to
                                          angle of sideslip */

 protected:

  // External model access:
  const jeod::DynBody       & body; /* (--) The body in the atmosphere */
  ExtendedPlanetaryDerivedState & planet_rel_state; /* (--)
        The state relative to the planet frame */
  AtmosphereExecInterface       & atmos_exec; /* (--) for subscription mgmt. */
  const AtmosExecOutput         & atmos;/* (--) atmospheric parameters. */
  const double * reference_length{nullptr}; /* (m)
        Pointer to externally-defined reference length.
        Used only for full-calculation. */

  // Internal variables.
  unsigned int compute_angles_subscriptions{0}; /* (--)
        Count of the number of external models needing the computation of the
        flight-path-body angles. */
  unsigned int complete_calculation_subscriptions{0}; /* (--)
      Count of the number of external models needing the complete calculation */
  bool ref_length_null_msg_sent{false}; /* (--) Has error message been sent. */
  double traj_to_body_RYP[3]{}; /* (rad)
        The Roll-Yaw-Pitch euler angles associated with the
        trajectory-to-body frame transformation.*/
  const double psfdeg_converter{1.19664723485755}; /* (--)
        A unit converter to convert from SI units to traditional units.
        This is a dimensionless quantity with a value of 1, or equivalently,
        1.19664723485755 ((deg/rad) ((lbf/ft^2)/(N/m^2))) */


 public:
  void set_reference_length( const double * ref_length_in);
  void update();

  void subscribe_complete_calculation();
  void unsubscribe_complete_calculation();
  void subscribe_angles_calculation();
  void unsubscribe_angles_calculation();
  unsigned int get_angles_subscription_count() const {
    return compute_angles_subscriptions;
  }
  void compute_T_inrtl_traj();

  AtmosRelativeState( const jeod::DynBody       & body_ref,
                      ExtendedPlanetaryDerivedState & planet_rel_state_ref,
                      AtmosphereExecInterface       & atmos_exec_ref);
  ~AtmosRelativeState() override = default;
  AtmosRelativeState (const AtmosRelativeState &) = delete;
  AtmosRelativeState & operator= (const AtmosRelativeState &) = delete;

 protected:
  void activate() override;
  void deactivate() override;

  void update_zero_vel();
  void compute_angles();
  void compute_fpangle_azimuth();
  void compute_wind_stability_transforms();
  void compute_accel_wind();
  void compute_alternate_angles();
  void compute_dynamic_pressure_extras();
  void compute_reynolds_number();
  void check_euler_for_nan();
  // This method is virtual purely to allow testing of check_euler_for_nan()
  virtual void normalize_T_traj_body();
};

} // namespace cml

#endif
