# Copyright 2026 National Aeronautics and Space Administration
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

# We're intentionally using the public-facing CML makefile and not the internal unit
# sim makefile. This is so we can test building all of the CML models in a Trick
# environment.
CML_TRICK_BUILD=1
include ${CML_HOME}/mkspecs/cml.mk

# Still use internal JEOD makefile.
include ${CML_HOME}/mkspecs/internal/jeod.mk

export TRICK_CXXFLAGS += -I${JEOD_HOME}/.. -I${JEOD_HOME}/models -std=c++17
