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
# adjusting the core properties of body_1 and excluding the mass properties of
# a completely separate body that isn't attached to the main mass tree.

# Since the body being deatched isn't part of the main mass tree this ends
# up being the same setup as RUN_0_1, producing the same results as the
# main mass tree isn't affected from the detach process.

from Modified_data.setup import setup_0_1
setup_0_1(so, dynamics)

so.adjust_0.detach_sub_tree = so.body[3]
