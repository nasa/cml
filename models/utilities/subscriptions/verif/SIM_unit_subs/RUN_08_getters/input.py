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

print('\n'
'**********************************************************************\n'
'enabled:     %d   (1)\n'
'initialized: %d   (0)\n'
'active:      %d   (0)\n'
'**********************************************************************'
%(subs_verif.subs.is_enabled(),
subs_verif.subs.is_initialized(),
subs_verif.subs.is_active()))

subs_verif.subs.initialize()
subs_verif.subs.subscribe()

print('Initialize and Subscribe\n'
'**********************************************************************\n'
'enabled:     %d   (1)\n'
'initialized: %d   (1)\n'
'active:      %d   (1)\n'
'**********************************************************************'
%(subs_verif.subs.is_enabled(),
subs_verif.subs.is_initialized(),
subs_verif.subs.is_active()))

trick.stop(0)
