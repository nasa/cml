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

exec(open("Log_data/log_vec_and_mat.py").read())
exec(open("Log_data/log_data.py").read())

exec(open("Modified_data/env_setup.py").read())

veh1.atmos_exec.subscribe()
veh2.atmos_exec.subscribe()

# See the Inform messages
trick.cml.message.set_publish_level (trick.cml.message.Inform)

trick.stop(1000.0)
