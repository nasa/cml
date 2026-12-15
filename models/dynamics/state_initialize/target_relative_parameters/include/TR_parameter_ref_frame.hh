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
PURPOSE:
   (Provide the coordinate axes of a reference frame defined by 2 vectors and
   used in multiple places in the TargetRelative_StateParameter class)

LIBRARY DEPENDENCIES:
   (
    (../src/TR_parameter_ref_frame.cc)
   )

PYTHON_MODULE: (cml)

PROGRAMMERS:
   (
    ((Jeremy Rea) (NASA) (May 2017) (Initial implementation))
    ((Gary Turner) (OSR) (March 2021) (V&V))
   )

*******************************************************************************/
#ifndef CML_TR_PARAMETER_REF_FRAME_HH
#define CML_TR_PARAMETER_REF_FRAME_HH

#include <string>

namespace cml {

/*****************************************************************************
TR_Parameter_RefFrame
Purpose:A class that specifies the 3 basis vectors of a frame defined by 2
vectors, A and B:
u_hat : A
n_hat: A x B
p_hat: n_hat x A (tangent at A to the great circle containing A and B, in
       the direction of B)
All vectors are expressed in the planet-centered-planet-fixed (PCPF) frame.
*****************************************************************************/
class TR_Parameter_RefFrame {
  public:
    double u_hat[3]{}; /* (--) unit-vector defining frame axis.*/
    double n_hat[3]{}; /* (--) unit-vector defining frame axis.*/
    double p_hat[3]{}; /* (--) unit-vector defining frame axis.*/

  protected:
    std::string name; /* (--)
      name of instance for error reporting.*/
    const double cos_0_01_deg = 0.999999984769129; /* (--)
      Alignment-tolerance is defined by minimum range angle of 0.01 deg
      i.e: cos( 0.01 deg) = 0.999999984769129*/


  public:
    explicit TR_Parameter_RefFrame(std::string name_);
    virtual ~TR_Parameter_RefFrame() = default;

    bool compute_frame( const double vec_A[3],
                        const double vec_B[3]);
};

} // namespace cml

#endif
