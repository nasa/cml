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
  (A dummy model that executes messages using the CML message handler)

Programmers:
  (((Gary Turner) (OSR) (March 2023) (ANTARES) (Initial version))
   ((Nino Tarantino) (CACI) (April 2026) (CML) (Refactor for unit testing and mocking))
  )
*******************************************************************************/
#ifndef CML_SAMPLE_MODEL_HH
#define CML_SAMPLE_MODEL_HH
#include <string>

#include "cml/models/utilities/cml_message/include/cml_message.hh"
struct SampleModel {
  bool terminate {false}; /* (--) If true, will terminate the sim on the next update() call */

  void update()
  {
      int ii = 4;
      std::string part2 = "is a collection of ";

      cml::message::publish(
          cml::message::Error,
          __FILE__, __LINE__,
          "This ",part2, ii, " arguments");

      cml::message::publish(
          cml::message::Warning,
          __FILE__, __LINE__,
          "This ",part2, ii," arguments");

      cml::message::status(
          "This ",part2, ii," arguments");

      cml::message::publish(
          cml::message::Inform,
          __FILE__, __LINE__,
          "This ",part2,ii," arguments");

      cml::message::publish(
          cml::message::Debug,
          __FILE__, __LINE__,
          "This ",part2,ii," arguments");

      if (terminate) {
        cml::message::fail(
            __FILE__, __LINE__,
            "This is ","a ","terminal error");
      }
    }
};
#endif
