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

# Check the application of an impulse when the vent-body is root,
exec(open("RUN_impulse_nominal/input.py").read())
# reverse the order of attaching, should produce the same composite body.
ventset_obj.attach.set_parent_body(ventset_obj.vent_body)
ventset_obj.attach.set_subject_body(ventset_obj.root_body)
