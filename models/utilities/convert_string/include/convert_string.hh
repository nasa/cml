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
  (Utility to convert strings to various number formats.)

PYTHON_MODULE: (cml)

PROGRAMMERS:
  (((Daniel Ghan)(OSR)(October 2021)(Antares)(Initial version)))
*******************************************************************************/

#ifndef CML_CONVERT_STRING_HH
#define CML_CONVERT_STRING_HH

#include <cstdlib>
#include <cstring>
#include <string>
#include <type_traits>
#include "cml/models/utilities/cml_message/include/cml_message.hh"

namespace cml {

/*******************************************************************************
ConvertString
Purpose:(Utility to convert strings to various formats.)
*******************************************************************************/
class ConvertString {
 public:
  template<typename T> static T convert(const std::string& str);
  template<typename T> static T convert(const char* str);
 private:
  template<typename T> static T convert_numeric(const char* str);
};


/*******************************************************************************
convert
Purpose:(Performs validity checks and converts strings into the desired format.)
*******************************************************************************/
template<typename T> T ConvertString::convert(const std::string& str) {
  return convert<T>(str.c_str());
}
template<typename T> T ConvertString::convert(const char* str) {
  static_assert(std::is_arithmetic_v<T>, "String conversion only valid for numeric types");

  if (str == nullptr) {
    message::error(__FILE__, __LINE__, "Bad Pointer\n",
      "A null pointer was passed into ConvertString::convert.\n");
    return 0;
  }

  return convert_numeric<T>(str);
}


/*******************************************************************************
convert_numeric
Purpose:(Converts strings into the desired numerical format.)
*******************************************************************************/
// Default: use strtol (string to long integer). This should cover all the
// shorter integer types (char, short, int).
template <typename T> inline
T ConvertString::convert_numeric(const char* str) {
  return strtol(str, nullptr, 10);
}
template <> inline
unsigned long ConvertString::convert_numeric<unsigned long>(const char* str) {
  return strtoul(str, nullptr, 10);
}
template <> inline
float ConvertString::convert_numeric<float>(const char* str) {
  return strtof(str, nullptr);
}
template <> inline
double ConvertString::convert_numeric<double>(const char* str) {
  return strtod(str, nullptr);
}
template <> inline
long long ConvertString::convert_numeric<long long>(const char* str) {
  return strtoll(str, nullptr, 10);
}
template <> inline
unsigned long long ConvertString::convert_numeric<unsigned long long>(const char* str) {
  return strtoull(str, nullptr, 10);
}
template <> inline
bool ConvertString::convert_numeric<bool>(const char* str) {
  if (std::strcmp(str, "true") == 0 || std::strcmp(str, "True") == 0 ||
      std::strcmp(str, "TRUE") == 0)
  {
    return true;
  }
  // otherwise return false, but first check for comparison against "false"
  // and drop an error message if neither "true" nor "false" is identified.
  else if (std::strcmp(str, "false") != 0 && std::strcmp(str, "False") != 0 &&
           std::strcmp(str, "FALSE") != 0)
  {
    message::error(
      __FILE__, __LINE__, "Unrecognized Boolean String\n",
      "The string ", str, " did not match \"true\" or \"false\" or equivalent.\n"
      "Conversion defaulting to false.\n");
  }

  return false;
}

} // namespace cml

#endif
