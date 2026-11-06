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

exec(open("Modified_data/env_setup.py").read())

# Insert specific initial conditions in the Unit_test files:
contact_obj.framework.data_file_name = "Unit_test_data/rate_data.txt"
contact_obj.framework.vars_file_name = "Unit_test_data/rate_variables.txt"

trick.add_read(7, '''
contact_obj.ref.composite_body.state.trans.position[0] = 0.3
contact_obj.ref.composite_body.state.trans.position[1] = 1.3
contact_obj.ref.composite_body.state.trans.position[2] = 2.3
contact_obj.ref.composite_body.state.rot.Q_parent_this.scalar = 0
contact_obj.ref.composite_body.state.rot.Q_parent_this.vector[0]= 0
contact_obj.ref.composite_body.state.rot.Q_parent_this.vector[1]= 0
contact_obj.ref.composite_body.state.rot.Q_parent_this.vector[2]= 1
''')


trick.stop(7.8)
