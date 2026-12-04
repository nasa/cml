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

# cml_unit_sim.mk
# ---------------
#
# This file is intended to be included by all unit sims in the CML repo. It sets
# default build arguments that we want for testing content in CML. It is not
# intended for external use.

CML_HOME := $(abspath $(dir $(lastword $(MAKEFILE_LIST)))/../..)

CML_BUILD_DEBUG := 1
include ${CML_HOME}/mkspecs/cml.mk
include ${CML_HOME}/mkspecs/internal/jeod.mk

TRICK_CFLAGS += -g -I. -Wall -Wextra -Werror
TRICK_CXXFLAGS += -g -I. -std=c++17 -Wall -Wextra -Werror
TRICK_SFLAGS += -I${JEOD_HOME}/lib/jeod/JEOD_S_modules -I.

# Sanitizer options for unit sims.
TRICK_CFLAGS += -fsanitize=address,undefined
TRICK_CXXFLAGS += -fsanitize=address,undefined
TRICK_LDFLAGS += -fsanitize=address,undefined

TRICK_CXXFLAGS += -I${JEOD_HOME}/..
