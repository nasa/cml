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

import sys
import unittest
import math

exec(open("Modified_data/fake_sys_argv.py").read())

class Test(unittest.TestCase):

    def test_scalar_second_derivative(self):
        sd = trick.ScalarSecondDerivative()

        is_good, deriv = sd.compute(math.sin(0.0), 0.0)

        is_good, deriv = sd.compute(math.sin(0.1), 0.1)

        is_good, deriv = sd.compute(math.sin(0.2), 0.2)

        is_good, deriv = sd.compute(math.sin(0.3), 0.3)

        # test duplicate value and time to trip up sd.compute() 
        is_good, deriv = sd.compute(math.sin(0.3), 0.3)

unittest.main(argv=["antares"])
