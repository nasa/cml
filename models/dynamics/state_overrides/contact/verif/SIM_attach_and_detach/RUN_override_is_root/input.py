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

# Override variables
contact_obj.framework.data_file_name = "Unit_test_data/data_is_root.txt"
contact_obj.framework.vars_file_name = "Unit_test_data/variables_is_root.txt"

# Separate override body from its parent body ("root-body")
trick.add_read(1.5, "contact_obj.override.detach()")

trick.add_read(5,'''
contact_obj.ref.composite_body.state.trans.position[0] = -0.5
contact_obj.ref.composite_body.state.trans.position[1] = -1.0
''')
trick.add_read(6,'''
contact_obj.ref.composite_body.state.trans.position[0] = 0.5
contact_obj.ref.composite_body.state.trans.position[1] = 1.0
''')
