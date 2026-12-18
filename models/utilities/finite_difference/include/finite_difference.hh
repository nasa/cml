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
   (Estimate derivatives using finite differences.)

Assumptions and Limitations:
   ((These classes compute derivatives using second-order backwards difference
     methods.  These methods require several function evaluations in order to
     generate a derivative.  When the object cannot yet compute a derivative,
     its compute method returns false and sets the derivative argument to 0.0.
     Once it has enough data, the compute method returns true and sets the
     derivative argument to the computed derivative.)
    (The compute methods of these objects should be called as scheduled jobs,
     not as derivative jobs.)
    (There is no protection for calling compute twice with the same time
     input.))

Library Dependency:
   ((../src/finite_difference.cc))

Programmers:
   (((Daniel Matz) (NASA) (July 2017) (Initial version)))
*******************************************************************************/
#ifndef CML_FINITE_DIFFERENCE_HH
#define CML_FINITE_DIFFERENCE_HH

// Tell SWIG to treat an argument with signature "double &derivative" as an
// output.  That is, when called from Python, the compute function will take two
// arguments (value and time), and will return two values (the bool and
// derivative).
#ifdef SWIG
%apply double *OUTPUT {double &derivative};
#endif

/**
 * Estimate the first derivative of a value using backwards difference
 */
class ScalarFirstDerivative {
    public:
        /**
         * Default constructor
         */
        ScalarFirstDerivative() = default;

        /**
         * Estimate the first derivative for a scalar value
         *
         * @note Calculating the derivative using a backwards difference requires two
         *       previous values. The output derivative value will be zero until there
         *       is enough previous data.
         *
         * @param[in] value Value of the function evaluated at the current time step
         * @param[in] time Current time
         * @param[out] derivative First derivative
         * @return `true` if enough previous values exist to estimate a derivative
         */
        bool compute(const double value,
                     const double time,
                     double &derivative);

    private:
        int pass_count{0}; /**< (--) Number of times compute() has been called */
        double value_im1{0.0}; /**< (--) Value at i minus 1 */
        double time_im1{0.0}; /**< (--) Time at i minus 1 */
        double value_im2{0.0}; /**< (--) Value at i minus 2 */
        double time_im2{0.0}; /**< (--) Time at i minus 2 */
};

/**
 * Estimate the first derivative of a vector using backwards difference
 *
 * Uses @ref ScalarFirstDerivative under the hood.
 */
class Vector3FirstDerivative {
    public:
        /**
         * Estimate the first derivative of a vector
         *
         * @see ScalarFirstDerivative::compute for usage notes
         *
         * @param[in] value Value of the function evaluated at the current time step
         * @param[in] time Current time
         * @param[out] derivative First derivative
         * @return `true` if enough previous values exist to estimate a derivative
         */
        bool compute(const double (&value)[3],
                     const double time,
                     double (&derivative)[3]);

    private:
        ScalarFirstDerivative scalar_first_derivative[3]; /**< (--)
            Container for 3 instances of ScalarFirstDerivative */
};

/**
 * Estimate the first derivative of a matrix using backwards difference
 *
 * Uses @ref ScalarFirstDerivative under the hood.
 */
class Matrix3x3FirstDerivative {
    public:
        /**
         * Estimate the first derivative of a matrix
         *
         * @see ScalarFirstDerivative::compute for usage notes
         *
         * @param[in] value Value of the function evaluated at the current time step
         * @param[in] time Current time
         * @param[out] derivative First derivative
         * @return `true` if enough previous values exist to estimate a derivative
         */
        bool compute(const double (&value)[3][3],
                     const double time,
                     double (&derivative)[3][3]);

    private:
        ScalarFirstDerivative scalar_first_derivative[3][3]; /**< (--)
            Container for 9 instances of ScalarFirstDerivative */
};

/**
 * Estimate the second derivative of a value using backwards difference
 */
class ScalarSecondDerivative {
    public:
        /**
         * Default constructor
         */
        ScalarSecondDerivative() = default;

       /**
         * Estimate the second derivative for a scalar value
         *
         * @note Calculating the derivative using a backwards difference requires three
         *       previous values. The output derivative value will be zero until there
         *       is enough previous data.
         *
         * @param[in] value Value of the function evaluated at the current time step
         * @param[in] time Current time
         * @param[out] derivative Second derivative
         * @return `true` if enough previous values exist to estimate a derivative
         */
        bool compute(const double value,
                     const double time,
                     double &derivative);

    private:
        int pass_count{0}; /**< (--) Number of times compute() has been called */
        double value_im1{0.0}; /**< (--) Value at i minus 1 */
        double time_im1{0.0}; /**< (--) Time at i minus 1 */
        double value_im2{0.0}; /**< (--) Value at i minus 2 */
        double time_im2{0.0}; /**< (--) Time at i minus 2 */
        double value_im3{0.0}; /**< (--) Value at i minus 3 */
        double time_im3{0.0}; /**< (--) Time at i minus 3 */
};


/**
 * Estimate the second derivative of a vector using backwards difference
 *
 * Uses @ref ScalarSecondDerivative under the hood.
 */
class Vector3SecondDerivative {
    public:
        /**
         * Estimate the second derivative of a vector
         *
         * @see ScalarSecondDerivative::compute for usage notes
         *
         * @param[in] value Value of the function evaluated at the current time step
         * @param[in] time Current time
         * @param[out] derivative Second derivative
         * @return `true` if enough previous values exist to estimate a derivative
         */
        bool compute(const double (&value)[3],
                     const double time,
                     double (&derivative)[3]);

    private:
        ScalarSecondDerivative scalar_second_derivative[3]; /**< (--)
            Container for 3 instances of ScalarSecondDerivative */
};

#ifdef SWIG
%clear double &derivative;
#endif

#endif
