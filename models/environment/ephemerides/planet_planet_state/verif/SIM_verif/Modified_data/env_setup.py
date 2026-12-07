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

dynamics.dyn_manager_init.sim_integ_opt = trick.sim_services.Runge_Kutta_4

jeod_time.time_manager_init.initializer = "UTC"
jeod_time.time_manager_init.sim_start_format = trick.TimeEnum.calendar
jeod_time.time_tai.update_from_name = "Dyn"
jeod_time.time_tai.initialize_from_name = "UTC"
jeod_time.time_tt.update_from_name = "TAI"
jeod_time.time_tt.initialize_from_name = "TAI"
jeod_time.time_ut1.update_from_name = "TAI"
jeod_time.time_ut1.initialize_from_name = "TAI"
jeod_time.time_utc.update_from_name = "TAI"
jeod_time.time_utc.calendar_year = 2016
jeod_time.time_utc.calendar_month = 6
jeod_time.time_utc.calendar_day = 15
jeod_time.time_utc.calendar_hour = 9
jeod_time.time_utc.calendar_minute = 0
