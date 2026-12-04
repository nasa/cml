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

#ifndef CML_CML_MESSAGE_MOCK_HH
#define CML_CML_MESSAGE_MOCK_HH
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <string>

#include "cml/models/utilities/cml_message/include/cml_message.hh"

namespace CMLMessage {

// Mock interface to CML's CMLMessage class
class Mock {
public:
    Mock();
    ~Mock();
    Mock(const Mock&) = delete;
    Mock& operator=(const Mock&) = delete;

    MOCK_METHOD(void, publish, (
        PublishLevel msg_level,
        const std::string& file,
        int line,
        const std::string& text));
};

} // namespace CMLMessage
#endif
