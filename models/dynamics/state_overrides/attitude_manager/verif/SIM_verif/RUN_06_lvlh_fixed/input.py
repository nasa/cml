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
This test verifies that the vehicle attitude can be fixed with respect to some provided reference frame.
In that case, we use the E-LVLH frame. 
'''
exec(open("Modified_data/nominalInput.py").read())

test.att_manager.subscribe_perturbation()
test.att_manager.set_ref_frame_state(test.ref_frame.frame.state)

log_vehicle_state(rate=0.1)
log_ref_frame_state(0.1)

trick.stop(20.0)