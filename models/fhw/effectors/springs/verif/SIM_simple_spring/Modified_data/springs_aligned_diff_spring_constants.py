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

veh_action.detach.springs.enabled      = True
veh_action.detach.springs.num_springs  = 2
veh_action.detach.springs.spring_array = trick.sim_services.alloc_type(2,
                                                   "cml::SimpleSpringIndividual")

#Spring 1
veh_action.detach.springs.spring_array[0].spring_constant    = 20
veh_action.detach.springs.spring_array[0].damping_constant   = 0.0
veh_action.detach.springs.spring_array[0].stroke             = 0.05
veh_action.detach.springs.spring_array[0].final_compression  = 0.0
veh_action.detach.springs.spring_array[0].position_action    = [0.0, 0.5, 0.0]
veh_action.detach.springs.spring_array[0].position_reaction  = [0.0, 0.5, 0.0]

# Spring 2
veh_action.detach.springs.spring_array[1].spring_constant    = 10
veh_action.detach.springs.spring_array[1].damping_constant   = 0.0
veh_action.detach.springs.spring_array[1].stroke             = 0.05
veh_action.detach.springs.spring_array[1].final_compression  = 0.0
veh_action.detach.springs.spring_array[1].position_action    = [0.0, -0.5, 0.0]
veh_action.detach.springs.spring_array[1].position_reaction  = [0.0, -0.5, 0.0]
