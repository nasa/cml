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

exec(open("RUN_0_verif/input.py").read())

gust_unit.gust.activate()
trick.add_read(5.5, "gust_unit.gust.deactivate()")
trick.add_read(5.5, "gust_unit.gust.activate()")
trick.add_read(11,  """
gust_unit.gust.deactivate()
print('*******************************************************')
print(' Turned off gust to reset it')
print('is-active:', gust_unit.gust.is_active())
gust_unit.gust.activate()
print(' Turned gust back on, reset')
print('is-active:', gust_unit.gust.is_active())
print('*******************************************************')
""")
trick.add_read(16,  "gust_unit.gust.deactivate()")
