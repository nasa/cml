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

exec(open("Log_data/log_data.py").read())

test.table_interp.subscribe()
test.table_prev.subscribe()
test.table_next.subscribe()
test.table_floor.subscribe()
test.table_ceil.subscribe()
test.table_round.subscribe()
test.table_wrap.subscribe()
test.table_reverse.subscribe()
test.table_single_array.subscribe()
test.table_single_vec.subscribe()

trick.stop(50)
