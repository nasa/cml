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

# Aero executive is disabled, when model goes to initialize and activate, it
# will return an error about being disabled.
# Executive will return immediately.
exec(open("input_common.py").read())
aero.interface.executive.change_table(aero.table_SYM_LDm)
print("\n"
"***** disabling executive now             **********************************\n"
"***** 3 errors follow:                    **********************************\n"
"****** - subscription to a disabled model **********************************\n"
"****** - interface fails due to executive failing to subscribe *************\n"
"****** - interface attempts to unsubscribe executive ***********************\n")
aero.interface.executive.disable()
trick.stop(0)
