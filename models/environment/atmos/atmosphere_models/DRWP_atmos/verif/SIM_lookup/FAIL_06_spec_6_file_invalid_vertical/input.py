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

# Based on RUN_06_spec_6_file, but the data load will be attempted with
# an assumption that the data file does not include a vertical winds component.
# Binary read should fail because the reader will advance to read the next
# profile number while it is still in the previous profile data so the next
# profile number will not match with expectation.
exec(open( "RUN_06_spec_6_file/input.py").read())
luwinds.lookup_table_winds.include_vertical_component = False
