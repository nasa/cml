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

#include <gmock/gmock.h>
#include <stdexcept>
#include <string>

#include "cml_message_mock.hh"
#include "cml/models/utilities/cml_message/include/cml_message.hh"

namespace {

cml::message::Mock* global_mock_ptr = nullptr;

} // namespace

namespace cml::message {

Mock::Mock() {
    if (global_mock_ptr != nullptr) {
        throw std::runtime_error("Multiple cml::message::Mock instances created for a single test!");
    }
    global_mock_ptr = this;
}

Mock::~Mock() {
    testing::Mock::VerifyAndClear(this);
    global_mock_ptr = nullptr;
}

void publish(
    PublishLevel msg_level,
    const std::string& file,
    int line,
    const std::string& text) {
    if (global_mock_ptr != nullptr) {
        global_mock_ptr->publish(msg_level, file, line, text);
    }
}

} // namespace cml::message
