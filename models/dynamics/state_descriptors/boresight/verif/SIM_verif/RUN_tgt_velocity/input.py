import math
exec(open("Log_data/log_data.py").read())
exec(open("Modified_data/env_setup.py").read())

bore.init_option = bore.INIT_WITH_FRAMES

bore.source_mass_init.get_mass_point(0).position = [0.0, 0.0, 0.0]
bore.target_mass_init.get_mass_point(0).position = [0.0, 0.0, 0.0]

bore.source_trans_init.position = [0.0, 0.0, 0.0]
bore.target_trans_init.position = [2.0, 3.0, math.sqrt(3.0)]

dynamics.dyn_manager.add_body_action(bore.source_mass_init)
dynamics.dyn_manager.add_body_action(bore.source_trans_init)
dynamics.dyn_manager.add_body_action(bore.source_rot_init)
dynamics.dyn_manager.add_body_action(bore.target_mass_init)
dynamics.dyn_manager.add_body_action(bore.target_trans_init)
dynamics.dyn_manager.add_body_action(bore.target_rot_init)

bore.framework.data_file_name = "Unit_test_data/boresight_tgt_velocity_data.txt"
bore.framework.vars_file_name = "Unit_test_data/boresight_tgt_velocity_variables.txt"

trick.stop(5)
