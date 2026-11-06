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

exec(open("Log_data/log_subscriptions.py").read())

print("\n"
"*************************************************************************\n"
"WARNING at t=6\n"
"   Cannot unsubscribe when there are no active subscriptions.\n"
"*************************************************************************")

subs_verif.subs.initialize()
subs_verif.subs.subscribe()
trick.add_read(1.0, "subs_verif.subs.subscribe()")
trick.add_read(2.0, "subs_verif.subs.unsubscribe()")
trick.add_read(3.0, "subs_verif.subs.subscribe()")
trick.add_read(4.0, "subs_verif.subs.unsubscribe()")
trick.add_read(5.0, "subs_verif.subs.unsubscribe()")
trick.add_read(6.0, "subs_verif.subs.unsubscribe()")
trick.add_read(7.0, """
subs_verif.subs.quiet_unsubscribe_warning = True
subs_verif.subs.unsubscribe()
""")

trick.stop(7.0)
