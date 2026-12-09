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
PURPOSE: ( Setup and solution using the quadratic formula.)

LIBRARY DEPENDENCY:
  (../src/quadratic_solver.cc)

PYTHON_MODULE: (cml)

PROGRAMMERS:
  (((Gary Turner) (OSR) (Sep 2023) (ANTARES) (new)))
***********************************************************************/
#ifndef CML_QUADRATIC_SOLVER_HH
#define CML_QUADRATIC_SOLVER_HH

namespace cml {

class QuadraticSolver {
 public:
  double a{0.0}; /* (--) Lead term, coefficient of x^2.*/
  double b{0.0}; /* (--) Coefficient of x^1. */
  double c{0.0}; /* (--) Coefficient of x^0. */
  double root1{0.0}; /* (--) value of one of the 2 roots of f(x).*/
  double root2{0.0}; /* (--) value of one of the 2 roots of f(x).*/
  bool   roots_exist{false}; /* (--) Flag indicating that real roots of f(x) exist.*/

  QuadraticSolver() = default;
  QuadraticSolver( double a_,
                   double b_,
                   double c_,
                   bool compute_roots = true);

  bool solve( bool compute_roots = true);

};

} // namespace cml

#endif
