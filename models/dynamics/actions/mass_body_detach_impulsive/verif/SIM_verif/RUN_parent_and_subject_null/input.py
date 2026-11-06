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

exec(open("RUN_central_impulse/input.py").read())

vehicle.bodyC.set_name("vehicleC")
mass_init (vehicle.mass_init_C, vehicle.bodyC)
vehicle.bodyD.set_name("vehicleD")
mass_init (vehicle.mass_init_D, vehicle.bodyD)
vehicle.attach_D_to_C.set_parent_body( vehicle.bodyC )
vehicle.attach_D_to_C.set_subject_body( vehicle.bodyD )
vehicle.attach_D_to_C.subject_point_name = "vehicleD"
vehicle.attach_D_to_C.parent_point_name = "vehicleC"

dynamics.dyn_manager.add_body_action( vehicle.attach_D_to_C )

vehicle.detach_D_from_C.set_subject_body( vehicle.bodyD )
vehicle.detach_D_from_C.impulse_magnitude = 5.0
vehicle.detach_D_from_C.subject_point_name = "vehicleD"
vehicle.detach_D_from_C.parent_point_name = "vehicleC"
dynamics.dyn_manager.add_body_action( vehicle.detach_D_from_C)
