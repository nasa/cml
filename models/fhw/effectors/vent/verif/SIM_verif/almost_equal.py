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

import numpy
def almostEqual(val1, val2):
  # need to check if signs between input values match. need to
  # do this before taking absolute values of inputs later on
  if (numpy.sign(val1) != numpy.sign(val2)):
    print("*** almostEqual(%f, %f) => signs of input values do not match ***"%(val1,val2))
    print("    cannot continue!!!")
    return False
  diff = abs(val1) - abs(val2)
  almostZero = abs(diff) < 0.000001
  #print("almostEqual(%f,%f) => difference = %f, almost equal = %d"%(val1, val2, diff, almostZero))
  return (almostZero)
