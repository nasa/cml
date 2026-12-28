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

/******************************** TRICK HEADER **********************************
PURPOSE:
   (Data structure for atmosphere executive output.)

PYTHON_MODULE: (cml)

PROGRAMMERS:
   (
    ((Gary Turner) (OSR) (Oct 2014) (Antares) (initial implementation))
   )
********************************************************************************/

#ifndef CML_ATMOSPHERE_EXEC_OUT_HH
#define CML_ATMOSPHERE_EXEC_OUT_HH

namespace cml {

class AtmosExecOutput {
  public:
    double temperature{0.0};             /* (K)      Temperature */
    double pressure{0.0};                /* (N/m2)   Pressure */
    double density{0.0};                 /* (kg/m3)  Density */
    double speed_of_sound{0.0};          /* (m/s)    Speed of sound */
    double dynamic_viscosity{0.0};       /* (N*s/m2) Dynamic viscosity */
    double mean_free_path{0.0};          /* (m)      Mean free path */
    double wind_angle_blowing_from{0.0}; /* (rad)    Wind from angle wrt North */
    double wind_angle_blowing_to{0.0};   /* (rad)    Wind to angle wrt North */
    double wind_vmag{0.0};               /* (m/s)    Wind velocity magnitude */
    double wind_velocity_tc[3]{};        /* (m/s)    Wind velocity vector (Topocentric) */
    double wind_velocity_td[3]{};        /* (m/s)    Wind vel vector (Topodetic - NED) */
    double wind_velocity_eci[3]{};       /* (m/s)    Wind velocity vector (ECI) */
    double atmos_new_time{0.0};          /* (s)      Time at latest update */

    AtmosExecOutput() = default;
    virtual ~AtmosExecOutput() = default;
    AtmosExecOutput (const AtmosExecOutput&) = delete;
    AtmosExecOutput & operator = (const AtmosExecOutput&) = delete;

    void zero_outputs() { // Zeros everything except atmos_new_time
      temperature = pressure = density = speed_of_sound = dynamic_viscosity =
          mean_free_path = wind_angle_blowing_from = wind_angle_blowing_to =
          wind_vmag = 0.0;
      for (unsigned int i = 0; i < 3; i++) {
        wind_velocity_tc[i] = wind_velocity_td[i] = wind_velocity_eci[i] = 0.0;
      }
    }
};

} // namespace cml

#endif
