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

'''
RUN_2* tests the application of the function-modifier.
We adjust trigger to require a value > 0.8
With abs-cosine modifier, this will be satisfied at t=4
and trigger 2 s after that.
'''

exec(open("RUN_2a_function_modifier_none/input.py").read())
verif.manager.trigger.function_modifier = trick.cml.EventTriggerBase.AbsCosine
