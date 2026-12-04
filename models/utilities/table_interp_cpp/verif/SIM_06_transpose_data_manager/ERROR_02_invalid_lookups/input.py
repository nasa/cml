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

# Check the filename entered actually exists.
# Use "Hello" as an arbitrary meaningless name
print("\n*** Test effect of trying to process a file that doesn't exist *****")
test.manager.process_data("data/Hello.txt")

# Check the name entered to be looked up actually exists.
# Use "Hello" as an arbitrary meaningless name
print("\n******** Test effect of fake configuration name *****")
test.manager.get_config("Hello")

# Note - model already disabled by invalid filename spec.
#        so don't need to actively disable it to test this.
print("\n******** Test effect of disabling model *****")
test.manager.process_data( "data/text_file.txt")

trick.stop(0)
