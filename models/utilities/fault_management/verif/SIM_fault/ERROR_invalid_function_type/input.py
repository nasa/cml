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

exec(open('RUN_linear/input.py').read())

print ("\n"
"********************************************************\n"
"ERROR - invalid function-type\n"
"********************************************************")
# Trigger set-up
test_object.trigger.value = 0.0

# Fault set-up
test_object.fault_function.name = "Error fault"
test_object.fault_function.type = 20

trick.stop(0)
