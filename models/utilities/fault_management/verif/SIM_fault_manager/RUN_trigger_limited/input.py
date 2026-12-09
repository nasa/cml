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

from Log_data.logging import log_no_int
log_no_int(0.1)

test_object.faults.enabled = True
test_object.faults.fault_file = "xml_files/trigger_limited.xml"

trick.add_read(0.7, "test_object.faults.unset_trigger_count('trigger')")

trick.stop(0.8)
