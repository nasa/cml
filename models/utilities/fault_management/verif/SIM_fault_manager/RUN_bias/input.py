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

test_object.faults.enabled = True
test_object.faults.fault_file = "xml_files/bias.xml"

# Change a trigger value
trick.add_read(3.0, 'test_object.faults.set_trigger_value("bias trigger", 4.0)')

# Enable a fault using set_fault_enabled
trick.add_read(5.0, 'test_object.faults.set_fault_enabled("Bias Fault Float", True)')

# Disable and re-enable a trigger
test_object.faults.set_fault_trigger_enabled("Bias Fault UInt", "bias trigger", False)
trick.add_read(5.0, """
test_object.faults.set_fault_trigger_enabled("Bias Fault UInt", "bias trigger", True)
""")

# Change a bias value
trick.add_read(5.0, 'test_object.faults.set_fault_param("Bias Fault Short", "bias", 100)')
# Unrecognized parameter, for code coverage
print ("\n"
"********************************************************\n"
"ERROR - unrecognized parameter, for code coverage\n"
"********************************************************")
test_object.faults.set_fault_param("Bias Fault Short", "Invalid", 0.0)

trick.stop(6.0)
