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
   (Defines the class that is used for computing relative states during separation.)

LIBRARY DEPENDENCIES:
   ((../src/separation_state.cc))

PYTHON_MODULE: (cml)

PROGRAMMERS:
   (((Gary Turner) (OSR) (April 2014) (Antares) (Replaces SEPKIN))
    ((Gary Turner) (OSR) (December 2014) (Antares)
                           (Greater protection, added subscription concept))
    ((Bingquan Wang) (OSR) (May 2017) (Antares)
                           (cleaned up the code per its IV&V code review))
   )

********************************************************************************/

#ifndef CML_SEPARATION_STATE_HH
#define CML_SEPARATION_STATE_HH

#include "jeod/models/utils/ref_frames/include/ref_frame.hh"
#include "jeod/models/utils/ref_frames/include/ref_frame_state.hh"
#include "jeod/models/utils/orientation/include/orientation.hh"
#include "jeod/models/dynamics/dyn_body/include/body_ref_frame.hh"
#include "jeod/models/dynamics/dyn_body/include/dyn_body.hh"
#include "jeod/models/dynamics/dyn_manager/include/dyn_manager.hh"
#include "cml/models/utilities/subscriptions/include/subscriptions.hh"
#include <string>

namespace cml {

class SeparationState : public SubscriptionBase
{
 public:
   // The relative state is the state of "subject" relative to and
   // expressed in "source".  "subject" and "source" are protected.
   bool generate_euler_angles{true}; /* (--)
       Flag indicating whether it is necessary to compute the Euler angles
       from frame to frame.  Default: True. */
   jeod::RefFrameState  rel_state; /* (--)
       the complete relative state between source and subject. */
   jeod::Orientation    rel_orientation; /* (--)
       the relative orientation of subject wrt source. Its purpose is to
       calculate the Euler angles, which are located in
       rel_orientation.euler_angles. If generate_euler_angles == false, the
       entire object will not be updated. The relative transformation matrix
       and quaternion are in rel_state.rot.T_parent_this and
       rel_state.rot.Q_parent_this, respectively. */
   double separation_distance{0.0}; /* (m) magnitude of rel_state.trans.position. */
   double separation_rate{0.0}; /* (m/s)
     Rate at which the separation distance changes.
     The component of the relative velocity along the line
     separating the two points.*/

 protected:
   bool frames_subscribed{false}; /* (--)
       The jeod::DynManager has subscriptions to the necessary frames on account
       of this instance.  Used to determine whether to unsubscribe. */

   // The state will be computed between two reference frames.
   // These are identified as "source" and "subject"
   jeod::RefFrame * source{nullptr};  /* (--) the root frame of the relative state,
                                     the "from" side of the relation. */
   jeod::BodyRefFrame * subject{nullptr};  /* (--) the other of the relative state, the "to"
                                          side of the relation. */

 public:
   SeparationState ();
   explicit SeparationState (const std::string & name_);
   ~SeparationState() override = default;
   SeparationState (const SeparationState&) = delete;
   SeparationState& operator = (const SeparationState&) = delete;

   void initialize( jeod::DynManager & dyn_manager_in,
                    jeod::DynBody & source_body,
                    jeod::DynBody & subject_body,
                    const std::string & source_name,
                    const std::string & subject_name) // DEPRECATED
   { (void)dyn_manager_in;
     initialize(source_body, subject_body, source_name, subject_name);}

   void initialize( jeod::DynManager & dyn_manager_in,
                    jeod::RefFrame     & source_frame,
                    jeod::BodyRefFrame & subject_frame) // DEPRECATED
   { (void)dyn_manager_in;
     initialize(source_frame, subject_frame);}


   void initialize( jeod::RefFrame     & source_frame,
                    jeod::BodyRefFrame & subject_frame);

   // Note: kludgy way to get around having an optional 3rd argument.
   // See issue #169
   void initialize( jeod::DynBody      & source_body,
                    jeod::BodyRefFrame & subject_frame)
   {
     initialize(source_body, subject_frame, "");
   }
   void initialize( jeod::DynBody      & source_body,
                    jeod::BodyRefFrame & subject_frame,
                    const std::string  & source_name);

   // Note: kludgy way to get around having an optional 3rd argument.
   // See issue #169
   void initialize( jeod::RefFrame     & source_frame,
                    jeod::DynBody      & subject_body)
   {
     initialize(source_frame, subject_body, "");
   }
   void initialize( jeod::RefFrame     & source_frame,
                    jeod::DynBody      & subject_body,
                    const std::string  & subject_name);


   // Note: kludgy way to get around having an optional 3rd and 4th argument.
   // See issue #169
   void initialize( jeod::DynBody      & source_body,
                    jeod::DynBody      & subject_body)
   {
     initialize(source_body, subject_body, "", "");
   }
   void initialize( jeod::DynBody      & source_body,
                    jeod::DynBody      & subject_body,
                    const std::string  & source_name)
   {
     initialize(source_body, subject_body, source_name, "");
   }
   void initialize( jeod::DynBody      & source_body,
                    jeod::DynBody      & subject_body,
                    const std::string  & source_name,
                    const std::string  & subject_name);

   virtual void update( );
   jeod::RefFrame* get_source() {return source;}
   jeod::BodyRefFrame* get_subject() {return subject;}

 protected:
   jeod::BodyRefFrame *  initialize_find_frame (jeod::DynBody & body,
                                                const std::string & frame_name,
                                                const std::string & body_type);
   void activate() override;
   void deactivate() override;

};

} // namespace cml

#endif
