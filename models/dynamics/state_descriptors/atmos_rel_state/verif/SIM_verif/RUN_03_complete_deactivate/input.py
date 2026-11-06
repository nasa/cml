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

exec(open( "RUN_02_complete_calc/input.py").read())

trick.add_read(2.0, """
print('*******************************')
print('Angle-calc subscription count:1')
print(atmos_rel_verif.atmos_rel.get_angles_subscription_count())
print('*******************************')
atmos_rel_verif.atmos_rel.subscribe_angles_calculation()
print('*******************************')
print('Angle-calc subscription count:2')
print(atmos_rel_verif.atmos_rel.get_angles_subscription_count())
print('*******************************')
atmos_rel_verif.atmos_rel.unsubscribe_angles_calculation()
print('*******************************')
print('Angle-calc subscription count:1')
print(atmos_rel_verif.atmos_rel.get_angles_subscription_count())
print('*******************************')
""")
trick.add_read(3.0, "atmos_rel_verif.atmos_rel.unsubscribe_angles_calculation()")
trick.add_read(5.0, """
print('*******************************')
print('Angle-calc subscription count:0')
print(atmos_rel_verif.atmos_rel.get_angles_subscription_count())
print('*******************************')
""")
trick.add_read(6.0, "atmos_rel_verif.atmos_rel.unsubscribe_complete_calculation()")
trick.add_read(8.0, """
print('*******************************')
print('Angle-calc subscription count:0')
print(atmos_rel_verif.atmos_rel.get_angles_subscription_count())
print('*******************************')
""")
trick.add_read(9.0, "atmos_rel_verif.atmos_rel.unsubscribe()")

trick.stop(11)
