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
  (Structure for data shared between scale factor models and jet-specific
   scale-factor data)

PYTHON_MODULE: (cml)

PROGRAMMERS:
  (((Daniel Ghan) (OSR) (Mar 2020) (ANTARES) (Initial implementation)))
******************************************************************************/

#ifndef CML_RCS_SCALE_FACTOR_INTERFACE_HH
#define CML_RCS_SCALE_FACTOR_INTERFACE_HH

namespace cml {

/*****************************************************************************
RcsScaleFactorInterfaceJet
Purpose:(Jet-specific data for RcsScaleFactorInterface)
*****************************************************************************/
class RcsScaleFactorInterfaceJet
{
 public:
  bool rcs_valve_open{false}; /* (--) true:  Jet valve is open
                               false: Jet valve is closed */
  double rcs_thrusting_start_time{-1.0}; /* (s) Sim-time when the jet valve opened */
  double rcs_thrusting_stop_time{-1.0};  /* (s) Sim-time when the jet valve closed */

  RcsScaleFactorInterfaceJet() = default;
};

/*****************************************************************************
RcsScaleFactorInterface
Purpose:(Structure for sharing data among scale-factor models)
*****************************************************************************/
class RcsScaleFactorInterface
{
 public:
  const unsigned int num_jets; /* (--) Number of jets in the system */

  double valve_rise_time{0.0};  /* (s)
        Time required for the solenoid to generate a magnetic field strong
        enough to open the valve */
  double valve_decay_time{0.0}; /* (s)
        Time required for the solenoid's magnetic field to weaken and allow
        the valve to close */

  // This is a pure virtual class. Any instantiation is expected to have a
  // a vector of something that inherits from RcsScaleFactorInterfaceJet
  // (with a length of num_jets). get_jet here is a way to give generic
  // scale-factor models access to the members of RcsScaleFactorInterfaceJet.
  virtual RcsScaleFactorInterfaceJet* get_jet(unsigned int id) = 0;

  RcsScaleFactorInterface( const unsigned int num_jets_)
  :
    num_jets(num_jets_)
  {}

  virtual ~RcsScaleFactorInterface() = default;
  RcsScaleFactorInterface(const RcsScaleFactorInterface&) = delete;
  RcsScaleFactorInterface & operator= (const RcsScaleFactorInterface&) = delete;
};

} // namespace cml

#endif
