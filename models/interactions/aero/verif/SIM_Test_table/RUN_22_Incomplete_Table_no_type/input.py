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

exec(open( "input_common.py").read())

# Either of these do the same job -- they both result in the failed
# initialization because of an unspecified data type.  The first additionally
# tests the load-all-tables-at-init capability, so go with that as default.
aero.interface.executive.load_all_tables_at_init = True

# Optional alternative:
#aero.incomplete_table.initialize()
