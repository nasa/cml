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

"""
Usage:
    ./path/to/ramtares/orion_veras/bin/python.py ./tools/runAnalysis.py
"""

# Define a list of directories (string entries) to load (monte or single run)
from veras import *
from antares.cml.models.dynamics.state_overrides.attitude_manager.verif.SIM_verif.tools.Analysis_vehicle_prescribed_attitude import (
    Analysis_vehicle_prescribed_attitude,
)

# Close any open figures (plt = matplotlib.pyplot)
plt.close('all')

##################################################################################################
# Data Loading
##################################################################################################
# Path to verif sim
sim_path = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

scenarios = []
scenarios.append("RUN_00_baseline")
scenarios.append("RUN_01_subscribe_perturbation_only")
scenarios.append("RUN_02_subscribe_maneuver_only")
scenarios.append("RUN_03_subscribe_both")
scenarios.append("RUN_04_subscribe_perturb_mid_mnvr")
scenarios.append("RUN_05_unsubscribe_perturbation")
scenarios.append("RUN_06_unsubscribe_maneuver")
scenarios.append("RUN_07_enforce_lat_vel")
scenarios.append("RUN_08_smoothing")
scenarios.append("RUN_09_random_rates")
scenarios.append("RUN_10_random_rates_smoothing")
scenarios.append("RUN_11_lvlh_fixed")

path = []
scenario_names = []
for idx in range(len(scenarios)):
    path.append(os.path.join(sim_path, scenarios[idx]))
    scenario_names.append(scenarios[idx])
simdata = SimulationData(path, Name=scenario_names, Quiet=True, LoadTRK=True)

a = Analysis_vehicle_prescribed_attitude(simdata)
a.run()
a.Report.build()
