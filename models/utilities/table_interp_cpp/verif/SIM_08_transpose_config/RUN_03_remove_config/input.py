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

# remove config successfully
print("*** Remove config succesfully ******************************************")
print("*** process_data will fail to create a table without a configuration ***")
print("*** initialization will fail without a table. **************************")
test.manager.remove_config( test.config1)
test.process_data()
test.initialize()
trick.stop(0)
