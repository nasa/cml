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
   (Defines the class that is used for computing relative states between two
   bodies, and expressing that in the LVLH frame of one of them.)

LIBRARY DEPENDENCIES:
   ((../src/lvlh_separation_state.cc))

PYTHON_MODULE: (cml)

PROGRAMMERS:
   (((Gary Turner) (OSR) (October 2020) (Antares) (new)))

********************************************************************************/

#ifndef CML_LVLH_SEPARATION_STATE_HH
#define CML_LVLH_SEPARATION_STATE_HH

#include "jeod/models/utils/lvlh_frame/include/lvlh_frame.hh"
#include "separation_state.hh"
#include <string>

namespace jeod {
class BasePlanet;
class BodyRefFrame;
class DynBody;
class DynManager;
class RefFrame;
}

namespace cml {

class LvlhSeparationState : public SeparationState
{
 public:
  jeod::LvlhFrame lvlh; /* (--)
     JEOD construct that provides the LVLH frame, including placing this frame
     in the ref-frame tree and fully updating its state.
     Note that in some instances of LvlhSeparationState, it may be necessary
     to use another pre-existing instance of LvlhFrame to avoid having two
     identical frames. In such a situation, this instance does not get used.
     The reference lvlh_ref always accesses the correct instance of LvlhFrame.*/

 protected:
   jeod::RefFrame * planet_centered_inertial; /* (--)
         pointer to the planet-center frame used for updating the LVLH frame.
         The pointer is used for subscription management.*/
   jeod::BodyRefFrame * lvlh_origin_frame; /* (--)
         pointer to the frame used for the origin of the LVLH frame, which is
         used for updating the LVLH frame.
         The pointer is used for subscription management.*/
  jeod::LvlhFrame & lvlh_ref; /* (--)
     Reference to the LVLH frame  In the default configuration, this simply
     references the LvlhFrame instance, "lvlh", but may reference an external
     LvlhFrame instance if one already exists. */
  const bool using_external_lvlh; /* (--)
     Flag indicating whether we are using the internal frame (lvlh), or an
     external LVLH frame.*/

 public:
  LvlhSeparationState();
  explicit LvlhSeparationState(jeod::LvlhFrame & lvlh_frame);
  ~LvlhSeparationState() override;
  LvlhSeparationState (const LvlhSeparationState&) = delete;
  LvlhSeparationState& operator = (const LvlhSeparationState&) = delete;

  // Note: kludgy way to get around having an optional 5th and 6th argument.
  // See issue #169
  void initialize ( jeod::DynManager  & dyn_manager,
                    const std::string & planet_name,
                    jeod::DynBody     & subject_body,
                    jeod::DynBody     & source_body)
   {
     initialize(dyn_manager, planet_name, subject_body, source_body, "", "");
   }
  void initialize ( jeod::DynManager  & dyn_manager,
                    const std::string & planet_name,
                    jeod::DynBody     & subject_body,
                    jeod::DynBody     & source_body,
                    const std::string & subject_name,
                    const std::string & source_name);

  void initialize ( jeod::DynManager   & dyn_manager,
                    jeod::BasePlanet   & planet,
                    jeod::BodyRefFrame & subject_frame,
                    jeod::BodyRefFrame & lvlh_origin_frame_);

  void initialize ( jeod::DynManager   & dyn_manager,
                    jeod::BodyRefFrame & subject_frame);

  void update() override;

 protected:
  void activate() override;
  void deactivate() override;
};

} // namespace cml

#endif
