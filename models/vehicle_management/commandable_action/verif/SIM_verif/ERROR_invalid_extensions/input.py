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

#This test is to check the safety net provided in the model to catch an error
# in a model extension in which the extension includes commands but provides
# them with no disposition.
exec(open("RUN_1a_simple_sequence/input.py").read())
test.direct_set.error.command_now = True
test.indirect_set.error.command_now = True

print ('\n'
'*************************************************************************\n'
'Error messages (x2):\n'
'Commands have no defined disposition.\n'
'*************************************************************************')
trick.stop(0)
