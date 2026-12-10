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

from Log_data.logging import log_default
log_default(0.1)

# Trigger set-up
test_object.trigger_str.Operator = trick.cml.TriggerBase.EQ
test_object.trigger_str.value = "go"
test_object.control_string = "stop"

# Fault set-up
test_object.fault_function.add_trigger_group(test_object.trigger_str_group);
test_object.fault_function.enabled = True
test_object.fault_function.type = trick.cml.FaultFunctionBase.Linear
test_object.fault_function.nominal = 2.0
test_object.fault_function.rate = 0.4

trick.add_read(2,"test_object.control_string = 'go'")
trick.add_read(3,"test_object.trigger_str.set_value('stop')")
trick.add_read(4,"test_object.control_string = 'stop'")
trick.stop(5.0)
