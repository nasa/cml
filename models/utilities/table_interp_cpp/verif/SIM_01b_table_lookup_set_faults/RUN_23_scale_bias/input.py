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

# Trying to scale and bias before loading data
test.generic_table.scale_data(2.0)
test.generic_table.bias_data(1.0)

exec(open("Modified_data/common_input.py").read())

# Scaling and biasing with a start index greater than the stop index
test.generic_table.scale_data(2.0, 3, 2)
test.generic_table.bias_data(1.0, 3, 2)

# Trying to scale and bias with an invalid stop index
test.generic_table.scale_data(2.0, 9999)
test.generic_table.bias_data(1.0, 3, 9999)
