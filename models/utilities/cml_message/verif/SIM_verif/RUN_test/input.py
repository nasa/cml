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

trick.cml.message.set_publish_level(trick.cml.message.Fail)
trick.add_read(1, "trick.cml.message.set_publish_level(trick.cml.message.Error)")
trick.add_read(2, "trick.cml.message.set_publish_level(trick.cml.message.Warning)")
trick.add_read(3, "trick.cml.message.set_publish_level(trick.cml.message.Status)")
trick.add_read(4, "trick.cml.message.set_publish_level(trick.cml.message.Inform)")
trick.add_read(5, "trick.cml.message.set_publish_level(trick.cml.message.Debug)")
trick.add_read(5, "verif.sample.terminate = True")
trick.stop(5)
