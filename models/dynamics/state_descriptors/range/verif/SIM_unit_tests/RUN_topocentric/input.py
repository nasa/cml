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

exec(open("Log_data/log_data.py").read())
log_range_model("range_to_pfix_internal_ref")
log_range_model("range_from_pfix")

exec(open("env_setup.py").read())

test.range_to_pfix_internal_ref.subscribe();
test.range_to_pfix_internal_ref.reference_data.position_type = trick.cml.PfixReferencePoint.topocentric
test.range_to_pfix_internal_ref.reference_data.direction_type = trick.cml.PfixReferencePoint.topocentric

test.range_from_pfix.subscribe();
test.range_from_pfix.reference_data.position_type = trick.cml.PfixReferencePoint.topocentric
test.range_from_pfix.reference_data.direction_type = trick.cml.PfixReferencePoint.topocentric
