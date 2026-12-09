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

exec(open("RUN_frame_equatorial/input.py").read())
# Trigger the error() in CorrelatedStateDispersion::transform_ra_dec_fp
verif.true_position = [0.0, 0.0, 0.0]

print ( \
'***********************************************************************\n' \
' Error follows when the attempt to generate RA, DEC and attitude fails.\n' \
' Result is to set RA = DEC=0 and align with NED\n' \
'***********************************************************************\n')
