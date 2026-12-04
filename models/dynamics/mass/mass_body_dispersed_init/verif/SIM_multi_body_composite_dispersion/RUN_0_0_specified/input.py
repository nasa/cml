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

# This run tests the case where composite-properties are set on body_0 by
# adjusting the core properties of the same body.
# The application is launched by using update with no argument after already
# assigning adjustable-body manually.
# The results of this run should match those of the other 0_0 runs.
from Modified_data.setup import setup_0_0
setup_0_0(so, dynamics)
so.adjust_0.adjustable_body = so.body[0]
trick.add_read(0, "so.adjust_0.update()")
