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

# Tests the calculation of the average winds across different domains.
# Also tests the blocking of the altitude warnings.
exec(open( "input_common.py").read())
for ii in range(3):
  drg.add_variable("luwinds.lookup_table_winds.average_wind[{0}]".format(ii))
#exec(open( "Log_data/log_average_wind.py").read())
trick.cml.message.set_publish_level( trick.cml.message.Inform)
luwinds.lookup_table_winds.subscribe()
luwinds.lookup_table_winds.load_DRWP_file("Binaries/DRWP_w_comp.bin", True, 2)
luwinds.lookup_table_winds.load_DRWP_file("Binaries/DRWP_no_w_comp.bin", False, 1771)
luwinds.lookup_table_winds.block_warnings = True

trick.add_read(1,"luwinds.lookup_table_winds.compute_average_wind()")
trick.add_read(2,"luwinds.lookup_table_winds.compute_average_wind(0)")
trick.add_read(3,"luwinds.lookup_table_winds.compute_average_wind(0,1000)")
trick.add_read(4,"luwinds.lookup_table_winds.compute_average_wind(0,10000)")
trick.add_read(5,"luwinds.lookup_table_winds.compute_average_wind(1)")
trick.add_read(6,"luwinds.lookup_table_winds.compute_average_wind(1,0,1000)")
trick.add_read(7,"luwinds.lookup_table_winds.compute_average_wind(1,0,10000)")
trick.add_read(8,"luwinds.lookup_table_winds.compute_average_wind(0,0.1)")
trick.add_read(9,"luwinds.lookup_table_winds.compute_average_wind(5,0,1000)")
trick.add_read(10,"luwinds.lookup_table_winds.compute_average_wind_interp(0,1000,10)")
trick.add_read(11,"luwinds.lookup_table_winds.compute_average_wind_interp(0,0,10)")
trick.add_read(12,"luwinds.lookup_table_winds.compute_average_wind_interp(0,0,10000,10)")
trick.add_read(13,"luwinds.lookup_table_winds.compute_average_wind_interp(1,0,1000,10)")
trick.add_read(14,"luwinds.lookup_table_winds.compute_average_wind_interp(0,0,1000,-10)")
trick.add_read(15,"luwinds.lookup_table_winds.compute_average_wind_interp(5,0,1000,10)")

trick.stop(15)
