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

# This test case repeats RUN_verif_name except that it moves the source around
# isntead of the subject.
exec(open("RUN_verif_name/input.py").read())
test_sep.subject_init.position = [0, 0.5, 0]
test_sep.source_init.position =  [0, 0,  -0.7]
test_sep.framework.vars_file_name = "Unit_test_data/variables_source.txt"

