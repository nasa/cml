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

# This run is based on its equivalent FAIL case.
# Instead of loading the corrupt data file prior to initialziation (which
# causes a terminal fault), the corrupt file is loaded post initialization,
# with a good file already loaded. This changes the fault signature from
# terminal failure to error.
exec(open( "input_common.py").read())
luwinds.lookup_table_winds.load_DRWP_file("Binaries/DRWP_no_w_comp.bin", False, 1771)
trick.cml.message.set_publish_level( trick.cml.message.Error)

trick.add_read(0,"""
luwinds.lookup_table_winds.load_DRWP_file("Binaries/corrupt_binaries/no_number_of_altitudes.bin", True, 11)
""")

trick.stop(0)
