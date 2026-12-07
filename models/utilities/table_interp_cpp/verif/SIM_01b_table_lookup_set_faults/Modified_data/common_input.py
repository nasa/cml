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

test.load_dependent_data()
test.load_independent_data()
test.generic_table.add_independent( test.tiv_2)
test.generic_table.add_independent( test.tiv_3)
test.manager.add_independent_variable( test.tiv_1)
test.manager.add_independent_variable( test.tiv_2)
test.manager.add_independent_variable( test.tiv_3)
test.manager.add_table( test.generic_table)
test.manager.initialize()

trick.stop(10)
