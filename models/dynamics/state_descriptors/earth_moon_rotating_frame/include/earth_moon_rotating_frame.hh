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
Purpose:
  (Define the class EarthMoonRotatingFrame, the class used for
   expressing the subject DynBody's state in the Synodic Earth-Moon
   Rotating Frame.
   This model uses the EphemBasedPointingRefFrame model to define the
   Synodic frame and adds configuration information to make the Synodic
   frame easily configurable.

Library dependencies:
  ((../src/earth_moon_rotating_frame.cc))

PYTHON_MODULE: (cml)

Programmers:
  ( ((Gary Turner) (OSR) (Aug 2019) (Antares) (initial))
  )

*******************************************************************************/
#ifndef CML_EARTH_MOON_ROTATING_FRAME_HH
#define CML_EARTH_MOON_ROTATING_FRAME_HH

#include "cml/models/dynamics/state_descriptors/pointing_ref_frame/include/ephem_based_pointing_ref_frame.hh"
#include "jeod/models/environment/ephemerides/ephem_manager/include/ephem_manager.hh"

namespace cml {

/*****************************************************************************
EarthMoonRotatingFrame
Purpose:(Contains configuration data and a PointingRefFrame instance
         representing a frame rotating with the Earth-Moon system.)
*****************************************************************************/
class EarthMoonRotatingFrame : public EphemBasedPointingRefFrame {

 // Member data
 public:
  enum FrameOrientation {
    Earth_Moon           = 1, // x-axis is from Earth to Moon, origin at Earth
    Earth__Moon_to_Earth = 2, // x-axis is from Moon to Earth, origin at Earth
    EMB_Moon             = 3, // x-axis is from EMBary to Moon, origin at EMBary
    EMB_Earth            = 4, // x-axis is from EMBary to Earth, origin at EMBary
    Moon_Earth           = 5, // x-axis is from Moon to Earth, origin at Moon.
    Moon__Earth_to_Moon  = 6  // x-axis is from Earth to Moon, origin at Moon.
  };
 protected:
  FrameOrientation orientation{EMB_Moon}; /* (--)
       Sets the orientation and origin of the frame.*/
  bool reverse_xy{false}; /* (--)
       Flag indicates the necessity to reverse the x and y-axes to
       support Earth__Moon_to_Earth and Moon__Earth_to_Moon.*/

 public:
  // Constructor and destructor
  explicit EarthMoonRotatingFrame (jeod::EphemeridesManager & ephem_manager_in);
  ~EarthMoonRotatingFrame() override = default;
   EarthMoonRotatingFrame (const EarthMoonRotatingFrame&) = delete;
   EarthMoonRotatingFrame & operator = (const EarthMoonRotatingFrame&) = delete;

  void initialize() override;
  void update() override;
  void set_orientation(FrameOrientation new_orientation);
};

} // namespace cml

#endif
