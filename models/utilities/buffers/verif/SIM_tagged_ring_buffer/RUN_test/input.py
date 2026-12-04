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

exec(open("Log_data/log_data.py").read())

trick.add_read(5, "test.sample.buffer.set_buffer_size(5)")
trick.add_read(15, "test.sample.buffer.set_buffer_size(10)")
trick.add_read(22, "test.sample.buffer.set_buffer_size(3)")
trick.add_read(27, "test.sample.buffer.set_buffer_size(1)")
trick.add_read(29, "test.sample.buffer.set_buffer_size(5)")
trick.add_read(35, "test.sample.buffer.set_buffer_size(0)")
trick.add_read(35, "test.sample.buffer.set_buffer_size(11)")

test.sample.lookup_tag = 8.0
trick.add_read(31, "test.sample.lookup_tag =37.75 ")
trick.add_read(33, "test.sample.buffer.require_exact_tag = True")
trick.add_read(36, "test.sample.buffer.require_exact_tag = False")
trick.add_read(37, "test.sample.buffer.proximity_threshold = 0.2")
trick.add_read(38, "test.sample.buffer.proximity_flag = True")
trick.add_read(39, "test.sample.lookup_tag = 32.5 ")
trick.add_read(40, "test.sample.lookup_tag = 36.6 ")
trick.stop(40)