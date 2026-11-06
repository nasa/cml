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

# Tests two features:
# process_reduced_file reads 2 lines from file_2.txt,
# file_2.txt has irregular line lengths
# it also has 3 lines.
# should detect irregular line lengths and that reading stops before the end of
# the file.
print("*** TEST detect irregular line length and file continuation beyond read")
test.process_reduced_file()

trick.stop(0)
