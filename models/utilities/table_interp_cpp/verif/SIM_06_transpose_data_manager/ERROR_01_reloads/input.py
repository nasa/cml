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

# Try a file with one line too long, this should work.
print("*** process data containing invalid independent data ***")
test.process_corrupt_data_reversed()

print("*** initialize without a table ***")
test.initialize()

# Try running with corrupt data on the long-side.  This should be fine.
test.process_corrupt_data_long()

print("*** re-process the data prior to initialization. ***")
test.process_corrupt_data_long()

# Now initialize
test.initialize()

print("*** Re-process data post-initialization ***")
test.process_internal_data()

trick.stop(0)
