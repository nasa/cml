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

# This test case initiates a 'dry mass" configuration on an empty body to
# emit an error.
exec(open("RUN_01_parallel_tanks/input.py").read())

# give the dummy_body a name
mass_test.dummy_body.set_name("dummy_body")

# trigger "update mass error" in dynamic_body_mass.cc, line 376
mass_test.dummy_body.initiate_dry_mass_config();

trick.stop(1)
