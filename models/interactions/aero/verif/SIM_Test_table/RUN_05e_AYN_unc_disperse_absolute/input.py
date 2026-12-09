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

# The RUN_05* run-set tests the computation and application of biases for each
# of the table-types, with uncertainties expressed as absolute values.  For
# AYN_unc, the biases will still be computed every cycle because the
# uncertainties themselves will be variable.
exec(open( "RUN_01e_AYN_unc/input.py").read())

aero.interface.executive.dispersion_active = True
