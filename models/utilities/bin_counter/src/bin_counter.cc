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
  times some variable of type double has a value that falls into specified bins

LIBRARY DEPENDENCIES:
  ((cml/models/utilities/cml_message/src/cml_message.cc))

ASSUMPTIONS:
  (Bin edges are monotonically increasing and bins are numerically adjacent.)

PROGRAMMERS:
  (
    ((Matthew Elmer, Gary Turner) (OSR) (Jun 2023)
      (Refactored content from GNC_PAR; Overhauled grok_bin_counter))
  )
*******************************************************************************/

#include <cstddef>
#include <limits>
#include <vector>
#include "../include/bin_counter.hh"
#include "cml/models/utilities/cml_message/include/cml_message.hh"

/*****************************************************************************
Constructors
*****************************************************************************/
CML_BinCounter::CML_BinCounter()
  :
  bins_ready(false),
  nbin(),
  bin_data(nullptr)
{}
/****************************************************************************/
CML_BinCounter::CML_BinCounter(
  const std::vector<double> & edges,
  bool closed_ends)
  :
  CML_BinCounter()
{
  set_data(edges, closed_ends);
}
/****************************************************************************/
CML_BinCounter::CML_BinCounter(
  double limit_a,
  double limit_b,
  unsigned int num_bins,
  bool closed_ends)
  :
  CML_BinCounter()
{
  set_data( limit_a, limit_b, num_bins, closed_ends);
}

/*****************************************************************************
set_data
Purpose:
  Sets the edge data for constructing the bins. Deletes all previous
  bin structure and counts for those bins.
Options:
 - Pass in a STL-vector of n edge values, there will be (n-1) bins from
   these n values
 - Pass in a C-style array of n edge values, there will be (n-1) bins from
   these n values
 - Pass in an upper limit and a lower limit and the number of bins;
   bins will be equally spaced ebtween the two limits.
*****************************************************************************/
void
CML_BinCounter::set_data(const std::vector<double> & edges,
                         bool closed_ends)
{
  bins.clear();
  bins_ready = false;

  const size_t n_edges = edges.size();
  // Sanity check for number of bins:
  if (n_edges <= 1 && closed_ends) {
    CMLMessage::error( __FILE__,__LINE__,
      "Cannot count into fewer than 1 bin.\n"
      "Bin group (",name,") cannot be used.\n");
    return;
  }

  // Sanity check for monotonicity of edges:
  for (size_t ii = 1; ii < n_edges; ii++) {
    if (edges[ii] <= edges[ii-1]) {
      CMLMessage::error( __FILE__,__LINE__,
        "Bin edges (bin-group name : ",name,") are malformed,\n"
        "they are not monotonically increasing.\n"
        "  edge(",ii-1,") = ",edges[ii-1],"\n"
        "  edge(",ii,  ") = ",edges[ii],  "\n"
        "Bin group cannot be used.\n");
      return;
    }
  }

  if (closed_ends) {
    nbin = n_edges - 1;
    bins.resize(nbin);

    bins[0].bin_floor = edges[0];
    for (size_t ii = 0; ii < nbin-1; ii++) {
      bins[ii].bin_ceil =
      bins[ii+1].bin_floor = edges[ii+1];
      bins[ii].count = 0;
    }
    bins[nbin-1].bin_ceil = edges[n_edges-1];
    bins[nbin-1].count = 0;
  }
  else {
    nbin = n_edges + 1;
    bins.resize(nbin);

    bins[0].bin_floor = std::numeric_limits<double>::lowest();
    for (size_t ii = 0; ii < nbin-1; ii++) {
      bins[ii].bin_ceil =
      bins[ii+1].bin_floor = edges[ii];
      bins[ii].count = 0;
    }
    bins[nbin-1].bin_ceil = std::numeric_limits<double>::max();
    bins[nbin-1].count = 0;
  }
  bins_ready = true;
  bin_data = bins.data();
}
/*****************************************************************************/
void
CML_BinCounter::set_data( double limit_a,
                          double limit_b,
                          unsigned int num_bins,
                          bool closed_ends)
{
  bins.clear();
  bins_ready = false;

  // Sanity check for number of bins:
  if (num_bins == 0) {
    CMLMessage::error( __FILE__,__LINE__,
      "Cannot count into fewer than 1 bin.\n"
      "Bin group (",name,") cannot be used.\n");
    return;
  }

  double interval;
  double lower_limit;
  double upper_limit;
  if (limit_b > limit_a) {
    interval = (limit_b - limit_a) / num_bins;
    lower_limit = limit_a;
    upper_limit = limit_b;
  }
  else if ( limit_b < limit_a) {
    interval = (limit_a - limit_b) / num_bins;
    lower_limit = limit_b;
    upper_limit = limit_a;
  }
  else {
    CMLMessage::error( __FILE__,__LINE__,
      "Cannot count into an infinitesimal domain.\n"
      "Bin group (",name,") cannot be used.\n");
    bins_ready = false;
    return;
  }

  if (closed_ends) {
    nbin = num_bins;
    bins.resize(nbin);

    bins[0].bin_floor = lower_limit;
    for (size_t ii = 0; ii < nbin-1; ii++) {
      bins[ii].bin_ceil    =
      bins[ii+1].bin_floor = lower_limit + static_cast<double>(ii+1) * interval;
      bins[ii].count = 0;
    }
    bins[nbin-1].bin_ceil = upper_limit;
    bins[nbin-1].count = 0;
  }
  else {// produce the same num_bins bins, but add overflow bins one either end.
    nbin = num_bins+2;
    bins.resize(nbin);

    bins[0].bin_floor = std::numeric_limits<double>::lowest();
    for (size_t ii = 0; ii < nbin-1; ii++) {
      bins[ii].bin_ceil =
      bins[ii+1].bin_floor = lower_limit + static_cast<double>(ii) * interval;
      bins[ii].count = 0;
    }
    bins[nbin-1].bin_ceil = std::numeric_limits<double>::max();
    bins[nbin-1].count = 0;
  }
  bins_ready = true;
  bin_data = bins.data();
}


/*****************************************************************************
insert
Purpose:Increments the count in the bin in which the specified value falls.
Note:
  Check each bin on the half-open interval [L, R) except for the last, which
  is a fully closed interval [L, R].
  Processing upward from lower limit requires special treatment of last
  bin (all but last upper bound are open).
  Processing downward from upper limit does not (all lower bounds are
  closed) so we do that.
*****************************************************************************/
void
CML_BinCounter::insert(double value)
{
  // Consider only values below upper edge and only if model passed sanity
  // check.
  if (bins_ready && value <= bins[nbin-1].bin_ceil) {
    for (auto bin = bins.rbegin(), end = bins.rend(); bin != end; ++bin) {
      if (value >= bin->bin_floor) {
        bin->count++;
        return;
      }
    }
  }
}


/*****************************************************************************
Method: apply_tolerance
Purpose:
  Modifies the specified bin edges, shifting them down slightly.
  The lower bin edge behaves as a closed end, so a value is in the bin if it
  is >= lower_edge. To allow for numerical rounding / truncation, it may be
  desirable in some circumstances to extend that boundary.
  For example, if the boundaries are set at {0, 1, 2} then a value of 0.9999999
  would be binned into the lower bin. It may be desirable to include values
  arbitrarily close to 1.0 into the upper bin and doing so requires lowering
  the bin edge to accommodate that desired allowance.
*****************************************************************************/
void
CML_BinCounter::apply_tolerance(double tol)
{
  if (!bins_ready) {
    CMLMessage::error( __FILE__,__LINE__,
      "Cannot apply bin tolerance, bins not ready\n");
    return;
  }

  for (size_t ii = 0; ii + 1 < nbin; ++ii) {
    const double shifted_boundary = bins[ii].bin_ceil - tol;
    bins[ii].bin_ceil = shifted_boundary;
    bins[ii+1].bin_floor = shifted_boundary;
  }

  if (bins[0].bin_floor != std::numeric_limits<double>::lowest()) {
    bins[0].bin_floor -= tol;
  }
}
