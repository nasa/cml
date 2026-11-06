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

#ifndef CML_EXEC_PROTO_MOCK_HH
#define CML_EXEC_PROTO_MOCK_HH
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "trick/exec_proto.h"

// Mock interface to free functions in Trick's exec_proto.h header
class ExecProtoMock final {
public:
    ExecProtoMock();
    ~ExecProtoMock();
    ExecProtoMock(const ExecProtoMock&) = delete;
    ExecProtoMock& operator=(const ExecProtoMock&) = delete;

    MOCK_METHOD(int, exec_terminate_with_return, (int, const char*, int, const char*));
};
#endif
