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

exec(open("RUN_subsc_off/input.py").read())

trick.add_read(200.0, """
planet_rel_state.relstate_name.subscribe()
planet_rel_state.relstate_direct.subscribe()
""")
trick.add_read(800.0, """
planet_rel_state.relstate_name.unsubscribe()
planet_rel_state.relstate_direct.unsubscribe()
""")
