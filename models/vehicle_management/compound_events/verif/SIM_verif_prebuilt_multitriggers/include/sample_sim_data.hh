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
PURPOSE: (
  A crude representation of the sim-side data structures.
  In a real sim, the events-manager would use data from the sim to monitor
  for events triggering. This class provides a collection of meaningless
  values just to test the interface to sim-values.
  )

   PROGRAMMERS:
     (((Gary Turner) (OSR) (Feb 2024) (ANTARES) (model verification)))
     ***********************************************************************/
#ifndef CML_SAMPLE_SIM_DATA_HH
#define CML_SAMPLE_SIM_DATA_HH
struct SampleSimData
{
  double time;
  double threshold;
  double trigger_var_arm[3];
  double trigger_var_disarm[3];
  double trigger_var_action[3];
  bool action_assgt;

  SampleSimData()
    :
    time(-1.0),
    threshold(2.5)
  {}
};
#endif
