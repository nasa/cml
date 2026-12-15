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
  (Define the class MassBodyDispersedInit, a class for initializing the core
   mass properties of a jeod::MassBody object to include dispersions.
   If the properties can just be dispersed across a known range, just use
   MassBodyInit. Use this class if the dispersion itself is variable.)

LIBRARY DEPENDENCIES:
  (../src/mass_body_dispersed_init.cc)

PYTHON_MODULE: (cml)

PROGRAMMERS:
  (((Gary Turner) (OSR) (August 2015) (Antares) (Initial version))
   ((Brent Caughron) (OSR) (July 2017) (Antares) (IV&V model code cleanup))
   ((Gary Turner) (OSR) (April 2018) (Antares) (Refactor))
   ((Brent Caughron) (OSR) (Mar 2021) (Antares) (Secondary IV&V)))
*******************************************************************************/
#ifndef CML_MASS_BODY_DISPERSED_INIT_HH
#define CML_MASS_BODY_DISPERSED_INIT_HH

#include "jeod/models/dynamics/body_action/include/mass_body_init.hh"

#include "mass_properties_dispersions.hh"

// Forward Declarations:
namespace jeod {
class DynManager;
}

namespace cml {

/*******************************************************************************
The instantiable replacement for MassBodyInit. The apply(...) method in this
class can be used as a direct replacement for the
MassbodyInit::apply(...) method.
*******************************************************************************/
class MassBodyDispersedInit : public jeod::MassBodyInit,
                              public MassPropertiesDispersionsFlags {
public:
  MassPropertiesDispersions disperse; /* (--) The dispersed values. */
  MassBodyDispersedInit() = default;
  ~MassBodyDispersedInit() override = default;
  MassBodyDispersedInit (const MassBodyDispersedInit& rhs) = delete;
  MassBodyDispersedInit& operator = (const MassBodyDispersedInit& rhs) = delete;

  void apply( jeod::DynManager & dyn_manager) override;
};

} // namespace cml

#endif
