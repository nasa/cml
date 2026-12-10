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

jeod_time.time_manager_init.initializer = "TAI"
jeod_time.time_manager_init.sim_start_format = trick.TimeEnum.days_since_epoch
jeod_time.time_tai.initializing_value = 0.0

dynamics.dyn_manager_init.sim_integ_opt = trick.sim_services.Runge_Kutta_4
dynamics.dyn_manager_init.mode = trick.DynManagerInit.EphemerisMode_SinglePlanet
dynamics.dyn_manager_init.central_point_name = "Earth"

vehicle.body.integ_frame_name = "Earth.inertial"
vehicle.body.set_name("test_vehicle")
vehicle.body.translational_dynamics = True
vehicle.body.rotational_dynamics = True

# Mass
vehicle.mass_init.set_subject_body(vehicle.body)
vehicle.mass_init.properties.mass = 1.0
vehicle.mass_init.properties.position  = [0,0,0]
vehicle.mass_init.properties.inertia_spec = trick.MassPropertiesInit.StructCG
vehicle.mass_init.properties.inertia = [[1,0,0],[0,1,0],[0,0,1]]
vehicle.mass_init.properties.pt_orientation.data_source = trick.Orientation.InputMatrix
vehicle.mass_init.properties.pt_orientation.trans = [[1,0,0],[0,1,0],[0,0,1]]


dynamics.dyn_manager.add_body_action( vehicle.mass_init)

# Gravity
vehicle.grav_controls_earth.source_name = "Earth"
vehicle.grav_controls_earth.active = True
vehicle.grav_controls_earth.spherical = True
vehicle.grav_controls_earth.gradient = False
vehicle.body.add_control( vehicle.grav_controls_earth )

#State
vehicle.state_initialize.set_subject_body(vehicle.body)
vehicle.state_initialize.body_frame_id = "composite_body"
vehicle.state_initialize.planet_name = "Earth"

vehicle.state_initialize.position_input_data_type = trick.cml.StateInitialize.Inertial
vehicle.state_initialize.velocity_input_data_type = trick.cml.StateInitialize.Inertial
vehicle.state_initialize.attitude_input_data_type = trick.cml.StateInitialize.EulerInertial_YPR
vehicle.state_initialize.att_rate_input_data_type = trick.cml.StateInitialize.BodyInertialRate
vehicle.state_initialize.yaw = 0.0
vehicle.state_initialize.pitch = 0.0
vehicle.state_initialize.roll = 0.0
vehicle.state_initialize.roll_rate_body = 0.0
vehicle.state_initialize.pitch_rate_body = 0.0
vehicle.state_initialize.yaw_rate_body = 0.0
vehicle.state_initialize.position = [6800000.0, 0.0, 0.0]
vehicle.state_initialize.velocity = [0.0, 8000.0, 0.0]
vehicle.state_initialize.active = True
dynamics.dyn_manager.add_body_action( vehicle.state_initialize)
