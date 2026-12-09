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
This test checks that a warning is issued when 
    - perturbation submodel is subscribed twice
    - maneuver submodel is subscribed twice
    - setting a NULL pointer as the Ref reference frame
    - setting a Ref reference frame after model activation
'''

exec(open("Modified_data/nominalInput.py").read())
test.att_manager.subscribe_perturbation()

print("""
################################################################
Setting Reference frame state to a NULL pointer.
Print warning and pass.
################################################################
""")
test.att_manager.set_ref_frame_state(test.null_frame_state)


trick.add_read(1.0, '''print("""
################################################################
Subscribing perturbation twice.
Print warning and ignore.
################################################################
""")''')
# Subscribe perturbation twice
trick.add_read(1.0, 
"test.att_manager.subscribe_perturbation()"
)

trick.add_read(1.0, '''print("""
################################################################
Subscribing maneuver twice.
Print warning and ignore.
################################################################
""")''')
# Subscribe maneuver twice
trick.add_read(1.0, 
"test.att_manager.subscribe_maneuver()\n"
"test.att_manager.subscribe_maneuver()"
)

trick.add_read(1.0, '''print("""
################################################################
Setting Reference frame state after model has already been activated.
Print warning and pass.
################################################################
""")''')
trick.add_read(1.0, 
"test.att_manager.set_ref_frame_state(test.null_frame_state)"
)

trick.stop(1.0)