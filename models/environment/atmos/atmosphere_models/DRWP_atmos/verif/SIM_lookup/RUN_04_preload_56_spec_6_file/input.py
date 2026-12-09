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

# Test model with a preload of a 5-element and a 6-element data set,
# and then specify the filename and profile.
# Should pick out the second set loaded, so agree with RUN_02.
exec(open( "RUN_03_preload_56_nospec/input.py").read())

luwinds.lookup_table_winds.drwpFileName = "Binaries/DRWP_w_comp.bin"
luwinds.lookup_table_winds.wind_number = 2
luwinds.lookup_table_winds.include_vertical_component = True
trick.stop(56)
