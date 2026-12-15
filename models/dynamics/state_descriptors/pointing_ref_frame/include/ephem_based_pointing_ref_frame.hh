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
  (Define the class EphemBasedPointingRefFrame.
   This is an almost trivial extension of PointingRefFrame, adding a
   reference to the Ephemerides Manager to ensure that the necessary
   frames are updated before updating the Pointing Frame.)

PYTHON_MODULE: (cml)

Programmers:
  ( ((Gary Turner) (OSR) (July 2019) (Antares) (initial))
  )

*******************************************************************************/
#ifndef CML_EPHEM_BASED_POINTING_REF_FRAME_HH
#define CML_EPHEM_BASED_POINTING_REF_FRAME_HH

#include "cml/models/utilities/subscriptions/include/subscriptions.hh"
#include "jeod/models/environment/ephemerides/ephem_manager/include/ephem_manager.hh"
#include "pointing_ref_frame.hh"

namespace cml {

/**
 * Extension of the @ref PointingRefFrame for cases where the Originating Frame
 * or Target Frame are ephemeris-based frames.
 *
 * This version should be used when the states of either the Originating Frame
 * or the Target Frame are known only by updates coming from the Ephemeris
 * Manager.
 */
class EphemBasedPointingRefFrame : public PointingRefFrame
{
 protected:
  jeod::EphemeridesManager & ephem_manager; /**< (--) Reference to the
                                                 JEOD Ephemerides Manager */
  /**
   * @ref PointingRefFrame::setup_frames "Sets up reference frames" and tells the
   *      JEOD Ephemeris Manager to update the ephemerides
   */
  void activate() override
  {
    if( setup_frames()) {
      ephem_manager.update_ephemerides();
      active = true;
      update();
    }
  }

 public:
  /**
   * Constructor
   *
   * @param mgr Reference to the JEOD Ephemeris Manager, which for most
   *            simulations will be the `jeod::DynManager` instance
   */
  explicit EphemBasedPointingRefFrame(jeod::EphemeridesManager & mgr)
    :
    ephem_manager(mgr)
  {}

  /**
   * Copy constructor deleted
   */
  EphemBasedPointingRefFrame (const EphemBasedPointingRefFrame&) = delete;

  /**
   * Copy assignment operator deleted
   */
  EphemBasedPointingRefFrame & operator = (const EphemBasedPointingRefFrame&) = delete;

  /**
   * Register the Pointing Frame with the dynamics/ephem manager so that it can
   * be used to represent the state of a vehicle
   */
  void initialize() override
  {
    // Register the frame with the dynamics/ephem manager so that it can be
    // used to represent the state of a vehicle
    ephem_manager.add_ref_frame( pointing_frame);
    SubscriptionBase::initialize();
  }
};

} // namespace cml

#endif
