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
  times some integer variable has specific values.)

LIBRARY DEPENDENCY:
  (../src/target_counter.cc)

PROGRAMMERS:
  (
    ((Matthew Elmer, Gary Turner) (OSR) (Jun 2023)
      (Refactored content from GNC_PAR; Overhauled grok_bin_counter))
  )
*******************************************************************************/
#ifndef CML_TARGET_COUNTER_HH
#define CML_TARGET_COUNTER_HH

#include <cstddef>
#include <string>
#include <vector>

/*****************************************************************************
CML_TargetCounterElement
Purpose: Contents of each element of the working vector
*****************************************************************************/
struct CML_TargetCounterElement {
  int value; /* (--)
    Target integer value to be counted */
  unsigned int count; /* (1)
    Counter. Incremented when variable = value. */
};


/*****************************************************************************
CML_TargetCounter
Purpose:
  Receives a value via the insert() command and bins it into one of
  a set of bins, each covering a finite domain.
*****************************************************************************/
class CML_TargetCounter {
 protected:
  std::vector<CML_TargetCounterElement> targets;  /* (--)
    The targets to be counting occurrences of. */
  size_t ntarget;  /* (--)
    Number of targets.*/
  const CML_TargetCounterElement* target_data;  /* (--)
    Array of targets data. For logging compatibility only.*/

 public:
  std::string name; /* (--)
    Name of group (for debugging purposes)*/
  CML_TargetCounter();
  explicit CML_TargetCounter( const std::vector<int> & targets_);
  CML_TargetCounter( int limit_a,
                     int limit_b);
  CML_TargetCounter(const CML_TargetCounter&) = delete;
  CML_TargetCounter& operator=(const CML_TargetCounter&) = delete;

  void insert(int value);
  bool does_val_exist(int val) const;

  void set_data( const std::vector<int> & targets_);
  void set_data( int limit_a,
                 int limit_b);
  template <size_t n_targets>
  void set_data( const int (&targets_)[n_targets])
  //                             int num_targets)
  {
    std::vector<int> targets_v( targets_, targets_+n_targets);
    set_data( targets_v);
  }
  size_t get_ntarget() const {return ntarget;}
};
#endif
