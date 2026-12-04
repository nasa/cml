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

# Test activating the model with no preloaded data files and a bad
# filename specification.
# Should fail when model activates at t=2.
exec(open( "input_common.py").read())

luwinds.lookup_table_winds.unsubscribe()

luwinds.lookup_table_winds.drwpFileName = "Binaries/DRWP_w_comp_bad.bin"
luwinds.lookup_table_winds.wind_number = 2
luwinds.lookup_table_winds.include_vertical_component = True

trick.add_read(2,"luwinds.lookup_table_winds.subscribe()")
