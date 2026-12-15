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

exec(open( "Log_data/log_data.py").read())

gust_unit.gust.gust_frame = trick.cml.GustModel.TD_FRAME
gust_unit.gust.direction = [1,0,0]
gust_unit.gust.maximum_magnitude = 100.0
gust_unit.gust.period   = 10.0

trick.add_read(5.5, "gust_unit.gust.activate()")
trick.add_read(18.0, "gust_unit.gust.start = True")

trick.stop(30)
