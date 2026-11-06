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
  times some variable of type double has a value that falls into specified bins)

ASSUMPTIONS:
  (Bin edges are monotonically increasing and bins are numerically adjacent.)

LIBRARY DEPENDENCY:
  (../src/bin_counter.cc)

PROGRAMMERS:
  (
    ((Matthew Elmer, Gary Turner) (OSR) (Jun 2023)
      (Refactored content from GNC_PAR; Overhauled grok_bin_counter))
  )
*******************************************************************************/
#ifndef CML_BIN_COUNTER_HH
#define CML_BIN_COUNTER_HH

#include <cstddef>
#include <string>
#include <vector>


/*****************************************************************************
CML_BinCounterElement
Purpose: Contents of each element of the working vector
*****************************************************************************/
struct CML_BinCounterElement {
  double value; /* (--)
  Target value to be counted, used by proximity counter */
  double bin_floor; /* (--)
    Bin lower bound.*/
  double bin_ceil; /* (--)
    Bin upper bound. */
  unsigned int count; /* (1)
    Counter. Incremented when falling in this specific bin.
    For Proximity element, incremented when value is the closest one among
    CML_BinCounterElement vector to the variable. */
};

/*****************************************************************************
CML_BinCounter
Purpose:
  Receives a value via the insert() command and bins it into one of
  a set of bins, each covering a finite domain.
*****************************************************************************/
class CML_BinCounter {
 protected:
  std::vector<CML_BinCounterElement> bins;  /* (--)
    The edges that separate each bin. */
  bool bins_ready; /* (--)
    Check on internal consistency of the edges in the bins array.*/
  size_t nbin;  /* (--)
    Number of bins. For logging compatibility only. */
  const CML_BinCounterElement* bin_data;  /* (--)
    Array of bins data. For logging compatibility only.*/

 public:
  std::string name; /* (--)
    Name of bin group (for debugging purposes)*/
  CML_BinCounter();
  explicit CML_BinCounter(const std::vector<double> & edges,
                          bool closed_ends = true);
  CML_BinCounter( double limit_a,
                  double limit_b,
                  unsigned int num_bins,
                  bool closed_ends = true);
  virtual ~CML_BinCounter() = default;
  CML_BinCounter(const CML_BinCounter&) = delete;
  CML_BinCounter& operator=(const CML_BinCounter&) = delete;

  void insert(double value);
  void set_data( const std::vector<double> & edges,
                 bool closed_ends = true);
  void set_data( double limit_a,
                 double limit_b,
                 unsigned int num_bins,
                 bool closed_ends = true);           
  void apply_tolerance(double tol);
  template <size_t n_edges>
  void set_data( const double (&edges)[n_edges],
                 bool closed_ends = true)
  {
    std::vector<double> edges_v( edges, edges+n_edges);
    set_data( edges_v, closed_ends);
  }
  size_t get_nbin() const {return nbin;}
};
#endif
