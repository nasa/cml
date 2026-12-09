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

# This run tests the case where composite-properties are set on body_1 by
# adjusting the core properties of body_0.
# Because body_1 is a child of body_0, adjusting properties of body_0 cannot
# affect composite-properties of body_1.  This should result in an error
# message, abort of the process, and data that matches the nominal case.
exec(open("RUN_nominal/input.py").read())
trick.add_read(1.0, "so.adjust_0_1.update( so.new_properties)")
