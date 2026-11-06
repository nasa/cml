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

exec(open("Log_data/log_activation_fails.py").read())

subs_verif.activation_fails.subscribe_name = "activation-failure test case"

# Add 3 pending subscriptions:
subs_verif.activation_fails.subscribe()
subs_verif.activation_fails.subscribe()
subs_verif.activation_fails.subscribe()
trick.add_read(1.0, """
print('\\n'
'********************************************************************\\n'
'ERROR at t=1 on model initialization.\\n'
'Should result in:\\n'
' - no initialization and\\n'
' - retention of pending subscriptions.\\n'
'********************************************************************')
subs_verif.activation_fails.initialize()
""")



trick.add_read(2.0,"""
print('\\n'
'********************************************************************\\n'
'ERROR at t=2 on model initialization.\\n'
'Should result in:\\n'
' - model initialization and\\n'
' - removal of pending subscriptions.\\n'
'********************************************************************')
subs_verif.activation_fails.initialize_on_failed_activation = True
subs_verif.activation_fails.initialize()
""")

trick.add_read(3.0,"""
print('\\n'
'********************************************************************\\n'
'Attempt to subscribe following initialization.\\n'
'Should result in:\\n'
' - no changes; failure of model activation leads to no subscription.\\n'
'********************************************************************')
subs_verif.activation_fails.subscribe()
""")

trick.stop(3)
