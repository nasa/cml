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

TRICK_CXXFLAGS += $(shell pkg-config libxml-2.0 --cflags)
TRICK_USER_LINK_LIBS += $(shell pkg-config libxml-2.0 --libs)
include ${CML_HOME}/mkspecs/internal/cml_unit_sim.mk
