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
This test verifies that the perturbation submodel is correcly subscribed and unsubscribed when
calling the appropriate methods.
It also checks that the attitude manager deactivation turns off the perturbation submodel.
'''

exec(open("Modified_data/nominalInput.py").read())

test.att_manager.subscribe_perturbation()
trick.add_read(1.0, 'test.att_manager.unsubscribe_perturbation()')
trick.add_read(2.0, 'test.att_manager.subscribe_perturbation()')
trick.add_read(3.0, 'test.att_manager.unsubscribe()')
log_status(rate=1.0)
log_vehicle_state(rate=1.0)

trick.stop(3.0)
