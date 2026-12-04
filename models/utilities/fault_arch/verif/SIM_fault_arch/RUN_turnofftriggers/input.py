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

exec(open("Log_data/log_default.py").read())
test_object.faults.fault_file = "xml_files/sinewave_var.xml"

test_object.faults.set_fault_trigger_enabled("Test Fault 1", "trigger 1", False)
test_object.faults.set_fault_trigger_enabled("Test Fault 1", "trigger 2", False)
test_object.faults.set_fault_trigger_enabled("Test Fault 2", "trigger 3", False)
test_object.faults.set_fault_trigger_enabled("Test Fault 2", "trigger 4", False)
test_object.faults.set_fault_trigger_enabled("Test Fault 3", "trigger 5", False)

trick.stop(30.0)
