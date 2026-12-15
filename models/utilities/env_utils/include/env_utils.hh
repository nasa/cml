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
PURPOSE: (Tools for reading environment variables.)

LIBRARY DEPENDENCIES:
    (
     (../src/env_utils.cc)
    )

PYTHON_MODULE: (cml)

PROGRAMMERS:
    (
     ((Nino Tarantino) (NASA) (09/16/26) (Use C++ interfaces))
    )
*******************************************************************************/
#ifndef CML_ENV_UTILS_HH
#define CML_ENV_UTILS_HH

#include <cstdlib>
#include <functional>
#include <iostream>
#include <stdexcept>
#include <string>

namespace cml {

/**
 * Retrieve the environment variable if it is set, otherwise terminate the program
 *
 * @param var_name Environment variable to retrieve
 * @param exit_fn  Function to be called if the variable is not set
 * @return         The contents of the environment variable
 */
inline std::string getenv_or_exit(
    const std::string& var_name,
    const std::function<void(int)>& exit_fn = std::exit)
{
    const char* value = std::getenv(var_name.c_str());
    if (value == nullptr) {
        std::cerr << "Error: Environment variable \"" << var_name << "\" is not set.\n";
        exit_fn(EXIT_FAILURE);
        return "";
    }
    return value;
}

/**
 * Retrieve the environment variable if it is set, otherwise return a user-defined default value
 *
 * @param var_name      Environment variable to retrieve
 * @param default_value Value to return if the variable is not set
 * @return              The contents of the environment variable if set, otherwise the default value
 */
inline std::string getenv_or_default(const std::string& var_name, const std::string& default_value)
{
    const char* value = std::getenv(var_name.c_str());
    if (value == nullptr) {
        return default_value;
    }
    return value;
}

/**
 * Retrieve the environment variable if it is set, otherwise throw an error
 *
 * @throws std::runtime_error If the environment variable is not set
 * @param var_name            Environment variable to retrieve
 * @return                    The contents of the environment variable
 */
inline std::string getenv_or_throw(const std::string& var_name) noexcept(false)
{
    const char* value = std::getenv(var_name.c_str());
    if (value == nullptr) {
        throw std::runtime_error("Error: Environment variable \"" + var_name + "\" is not set.");
    }
    return value;
}

/**
 * Expand all environment variables in a given string
 *
 * Recognizes both `${VAR}` and `$VAR` forms. For the braced form, the name is whatever
 * appears between the braces. For the bare form, the name runs until the next delimiter
 * (space, '/', etc.) or the end of the string. Environment variables are assumed to
 * begin with a letter and contain only letters, numbers, and underscores.
 *
 * If the string has neither of the aforementioned forms, it is considered to not contain
 * any environment variables. In this case, calling this function returns exactly what
 * was passed to it.
 *
 * @note Nested environment variables are not supported. Variables of the form
 *       `${SOME${VAR}}` will not expand correctly.
 *
 * @throws std::runtime_error If any expanded environment variable is not set
 * @param input String containing environment variables
 * @return      The original string with environment variables expanded
 */
std::string expand_env_variables(const std::string& input) noexcept(false);

} // namespace cml

#endif
