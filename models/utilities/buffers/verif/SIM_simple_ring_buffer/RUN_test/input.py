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
trick.stop(35)
