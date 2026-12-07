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

exec(open("RUN_3b1_disable_enable/input.py").read())
test.direct_set.act1.disable()
test.indirect_set.act1.disable()

trick.add_read(3,"""
test.direct_set.force_command( test.direct_set.act1)
test.indirect_set.force_command( test.indirect_set.act1)
""")
