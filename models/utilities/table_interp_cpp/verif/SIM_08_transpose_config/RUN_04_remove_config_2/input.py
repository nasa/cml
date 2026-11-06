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
test.manager.remove_config( test.config1)

print("*** fail to remove a second time, no match ****")
test.manager.remove_config( test.config1)

print("*** add config twice ***")
print("*** cannot remove; ambiguous match ***")
test.manager.add_config( test.config1)
test.manager.add_config( test.config1)
test.manager.remove_config( test.config1)

trick.stop(0)
