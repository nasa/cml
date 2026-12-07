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

env.de4xx.set_model_number(421)
exec(open("Log_data/log_data.py").read())
exec(open("Modified_data/env_setup.py").read())

def common_input (prop_time):
  test.prop_time = prop_time
  if prop_time > 0.0:
    log_test_data(prop_time)

  # Adjust the env so that planet aligns at end of integration
  # with respect to RUN_baseline
  jeod_time.time_tai.initializing_value = prop_time

  test.state_init.propagation_time = prop_time
  test.state_init.time_step = 1.0
  trick.stop(1)


def common_input_rev (prop_time):
  common_input(prop_time)
  test.prop_time = -prop_time
  test.state_init.propagation_time = -prop_time
  jeod_time.time_tai.initializing_value = 0
  trick.stop(2 + prop_time)
