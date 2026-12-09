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

#include "trick/exec_proto.h"

#include "exec_proto_mock.hh"

namespace {

ExecProtoMock* global_mock_ptr = nullptr;

} // namespace

ExecProtoMock::ExecProtoMock() {
    if (global_mock_ptr != nullptr) {
        throw std::runtime_error("Multiple ExecProtoMock instances created for a single test!");
    }
    global_mock_ptr = this;
}

ExecProtoMock::~ExecProtoMock() {
    testing::Mock::VerifyAndClear(this);
    global_mock_ptr = nullptr;
}

extern "C" int exec_terminate_with_return(int ret_code, const char* file_name, int line, const char* error) {
    if (global_mock_ptr != nullptr) {
        return global_mock_ptr->exec_terminate_with_return(ret_code, file_name, line, error);
    }
    return 1;
}
