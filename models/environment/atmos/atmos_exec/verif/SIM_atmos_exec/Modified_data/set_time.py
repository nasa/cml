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

def set_time_utc(year, month, day, hour, minute, second):
  exec(open("Modified_data/time_default_config.py").read())
  
  jeod_time.time_utc.calendar_year = year
  jeod_time.time_utc.calendar_month = month
  jeod_time.time_utc.calendar_day = day
  jeod_time.time_utc.calendar_hour = hour
  jeod_time.time_utc.calendar_minute = minute
  jeod_time.time_utc.calendar_second = second
  return;
