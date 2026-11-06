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

def log_add_3vec(group,var):
  for ii in range (0,3):
    group.add_variable(var + "[" + str(ii) + "]")
  return

def log_add_3x3mat(group,var):
  for ii in range (0,3):
    for jj in range (0,3):
      group.add_variable(var + "[" + str(ii) + "][" + str(jj) + "]")
  return
