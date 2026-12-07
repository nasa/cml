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
This test verifies that the maneuver and perturbation submodels can be applied sequentially to
reach a desired attitude and deadband about it.
No smoothing.
Desired attitude (RPY): Roll = 30deg ; Pitch = 0deg ; Yaw = 0deg
Resulting Quaternion: [0.96592583, -0.25881905, 0.0, 0.0]
'''
exec(open("Modified_data/nominalInput.py").read())

setTargetAttitude()
test.att_manager.subscribe_maneuver()
test.att_manager.subscribe_perturbation()

log_maneuver_attitude(rate=0.1)
log_perturbation_attitude(rate=0.1)
log_status(rate=0.1)

trick.stop(20.0)