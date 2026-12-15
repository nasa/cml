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

/********************************* TRICK HEADER *******************************
PURPOSE: (Tests the Cholesky algorithm)

PROGRAMMERS:
    (((Gary Turner) (OSR) (Initial Implementation))
     ((Dan Jordan ) (Jacobs) (11/2017) (Made test use common cholesky call)))
******************************************************************************/

#ifndef CML_TEST_CLASS_HH
#define CML_TEST_CLASS_HH

#include <cmath>

#include "../../../include/correlated_state_dispersion.hh"
#include "cml/models/utilities/math_utils/include/math_utils.hh"

class TestCorrelatedStateDispersion : public cml::CorrelatedStateDispersion  {
 public:
  double reconstruct[9][9];
  double delta[9][9];

  TestCorrelatedStateDispersion()
    :
    reconstruct()
    {
        // This is usually managed internally before cholesky_decomposition
        // runs, we must set it here for testing
        cml::CorrelatedStateDispersion::dimension = 9;
    };

  // Public interface to protected method
  void cholesky_decomposition() {
      cml::MathUtils::cholesky_decomposition( "test",
                                          &covariance[0][0],
                                          &sqrt_covariance[0][0],
                                          9);
      return;
  };
  void construct_covariance() {
    for (unsigned int jj = 0; jj < dimension; jj++) {
       for (unsigned int kk = 0; kk <= jj; kk++) {
        covariance[jj][kk] = ((kk+1) * 1.0) / ((jj+1) * 1.0);
       }
    }
  };

  void difference()
  {
    for (unsigned int ii = 0; ii < dimension; ii++) {
      for (unsigned int jj = 0; jj <= ii; jj++) {
        delta[ii][jj] = reconstruct[ii][jj] - covariance[ii][jj];
      }
    }
  };

  void reconstruct_mx()
  {
     for (unsigned int ii = 0; ii < dimension; ii++) {
        for (unsigned int jj = 0; jj <= ii; jj++) {
         reconstruct[ii][jj] = 0.0;
         for (unsigned int kk = 0; kk <= ii; kk++) {
           reconstruct[ii][jj]  += sqrt_covariance[ii][kk] *
                                   sqrt_covariance[jj][kk];
         }
       }
     }
  };

  private:
    TestCorrelatedStateDispersion (const TestCorrelatedStateDispersion&);
    TestCorrelatedStateDispersion & operator = (const TestCorrelatedStateDispersion&);
};
#endif
