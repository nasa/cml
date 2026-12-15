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

exec(open("RUN_interp_all/input.py").read())

# This test is used to perform all of the different options for calling
# associate_table_and_independent at table_lookup_set.cc. This
# test is using 4/6 of the lookup methods in order to make sure the
# model works as intended when using all lookup methods at once to ensure that they
# can be used separately but together at the same time.
testing_model.test_on_the_fly.lookup_method[0] = trick.cml.TableIndependentVariable.Prev
testing_model.test_so_defined.lookup_method[0] = trick.cml.TableIndependentVariable.Prev
testing_model.test_on_the_fly.lookup_method[1] = trick.cml.TableIndependentVariable.Next
testing_model.test_so_defined.lookup_method[1] = trick.cml.TableIndependentVariable.Next
testing_model.test_on_the_fly.lookup_method[2] = trick.cml.TableIndependentVariable.Floor
testing_model.test_so_defined.lookup_method[2] = trick.cml.TableIndependentVariable.Floor
testing_model.test_on_the_fly.lookup_method[3] = trick.cml.TableIndependentVariable.Ceil
testing_model.test_so_defined.lookup_method[3] = trick.cml.TableIndependentVariable.Ceil
