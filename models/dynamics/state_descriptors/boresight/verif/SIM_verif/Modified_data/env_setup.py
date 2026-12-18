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

dynamics.dyn_manager_init.mode = trick.DynManagerInit.EphemerisMode_EmptySpace
dynamics.dyn_manager_init.central_point_name = "Space"
dynamics.dyn_manager_init.sim_integ_opt = trick.sim_services.Runge_Kutta_4

bore.source_body.set_name("source_body")
bore.source_body.integ_frame_name = "Space.inertial"
bore.source_body.translational_dynamics = False
bore.source_body.rotational_dynamics = False

bore.target_body.set_name("target_body")
bore.target_body.integ_frame_name = "Space.inertial"
bore.target_body.translational_dynamics = False
bore.target_body.rotational_dynamics = False

# Source Body Mass
bore.source_mass_init.set_subject_body( bore.source_body)
bore.source_mass_init.properties.mass = 1.0
bore.source_mass_init.properties.position  = [0.0, 0.0, 0.0]
bore.source_mass_init.properties.inertia_spec = trick.MassPropertiesInit.StructCG
bore.source_mass_init.properties.inertia = [[1,0,0],[0,1,0],[0,0,1]]
bore.source_mass_init.properties.pt_orientation.data_source = trick.Orientation.InputMatrix

bore.source_mass_init.allocate_points(1)
bore.source_mass_init.get_mass_point(0).set_name("source_point")

# Source Body State
bore.source_trans_init.set_subject_body( bore.source_body)
bore.source_trans_init.body_frame_id = "composite_body"
bore.source_trans_init.reference_ref_frame_name = "Space.inertial"
bore.source_trans_init.position = [0.0, 0.0, 0.0]
bore.source_trans_init.velocity = [0.0, 0.0, 0.0]

bore.source_rot_init.set_subject_body( bore.source_body)
bore.source_rot_init.body_frame_id = "composite_body"
bore.source_rot_init.reference_ref_frame_name = "Space.inertial"
bore.source_rot_init.orientation.data_source  = trick.Orientation.InputEigenRotation
bore.source_rot_init.orientation.eigen_angle  = 0.0
bore.source_rot_init.orientation.eigen_axis   = [0.0, 0.0, 1.0]
bore.source_rot_init.ang_velocity             = [0.0, 0.0, 0.0]

# Target Body Mass
bore.target_mass_init.set_subject_body( bore.target_body)
bore.target_mass_init.properties.mass = 1.0
bore.target_mass_init.properties.position  = [0.0, 0.0, 0.0]
bore.target_mass_init.properties.inertia_spec = trick.MassPropertiesInit.StructCG
bore.target_mass_init.properties.inertia = [[1,0,0],[0,1,0],[0,0,1]]
bore.target_mass_init.properties.pt_orientation.data_source = trick.Orientation.InputMatrix
bore.target_mass_init.properties.pt_orientation.trans = [[1,0,0],[0,1,0],[0,0,1]]

bore.target_mass_init.allocate_points(1)
bore.target_mass_init.get_mass_point(0).set_name("target_point")

# Target Body State
bore.target_trans_init.set_subject_body( bore.target_body)
bore.target_trans_init.body_frame_id = "composite_body"
bore.target_trans_init.reference_ref_frame_name = "Space.inertial"
bore.target_trans_init.position = [0.0, 0.0, 0.0]
bore.target_trans_init.velocity = [0.0, 0.0, 0.0]

bore.target_rot_init.set_subject_body( bore.target_body)
bore.target_rot_init.body_frame_id = "composite_body"
bore.target_rot_init.reference_ref_frame_name = "Space.inertial"
bore.target_rot_init.orientation.data_source  = trick.Orientation.InputEigenRotation
bore.target_rot_init.orientation.eigen_angle  = 0.0
bore.target_rot_init.orientation.eigen_axis   = [0.0, 0.0, 1.0]
bore.target_rot_init.ang_velocity             = [0.0, 0.0, 0.0]

trick.stop(0)
