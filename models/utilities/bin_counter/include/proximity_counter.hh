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

/******************************** TRICK HEADER *********************************
PURPOSE:
  (Define structure and function prototypes for counting the number of
  times some variable of type double has a value that falls closest to each
  of a set of target values.)

LIBRARY DEPENDENCY:
  (../src/proximity_counter.cc)

PROGRAMMERS:
  (
    ((Matthew Elmer, Gary Turner) (OSR) (Jun 2023)
      (Refactored content from GNC_PAR; Overhauled grok_bin_counter))
    ((Hansen Lian) (OSR) (July 2026) (Inherits from BinCounter))
  )
*******************************************************************************/
#ifndef CML_PROXIMITY_COUNTER_HH
#define CML_PROXIMITY_COUNTER_HH

#include <cstddef>
#include <string>
#include <vector>

#include "cml/models/utilities/bin_counter/include/bin_counter.hh"

/*****************************************************************************
CML_ProximityCounter
Purpose:
  Receives a value via the insert() command and bins it into one of
  a set of bins, each covering a finite domain.
*****************************************************************************/
class CML_ProximityCounter : public CML_BinCounter {
 public:
  CML_ProximityCounter();
  explicit CML_ProximityCounter(const std::vector<double> & targets_);
  CML_ProximityCounter(const CML_ProximityCounter&) = delete;
  CML_ProximityCounter& operator=(const CML_ProximityCounter&) = delete;
  void set_data( const std::vector<double> & targets_);
  template <size_t n_targets>
  void set_data( const double (&new_targets)[n_targets])
  {
    std::vector<double> targets_v( new_targets, new_targets+n_targets);
    set_data( targets_v);
  }
  size_t get_ntarget() const {return nbin;}
};
#endif
