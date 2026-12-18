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

include(AddCMLLibrary)
add_cml_library(
    NAME
        utilities

    HEADERS
        bin_counter/include/bin_counter.hh
        bin_counter/include/proximity_counter.hh
        bin_counter/include/target_counter.hh
        buffers/include/simple_ring_buffer.hh
        buffers/include/tagged_ring_buffer.hh
        cml_message/include/cml_message.hh
        color_string/include/color_string.hh
        constraint_check/include/constraint.hh
        constraint_check/include/constraint_enum.hh
        constraint_check/include/constraint_set.hh
        constraint_check/include/constraint_test.hh
        constraint_check/include/constraint_test_templates.hh
        constraint_check/include/constraint_test_timed_templates.hh
        constraint_check/include/constraint_util.hh
        constraint_check/include/interval_constraint.hh
        constraint_check/include/threshold_constraint.hh
        constraint_check/include/valset_constraint.hh
        convert_string/include/convert_string.hh
        double_to_words/include/convert_double_to_words.hh
        env_utils/include/env_utils.hh
        fault_arch/include/sSensorFaults.hh
        fault_management/include/fault.hh
        fault_management/include/fault_bias.hh
        fault_management/include/fault_function.hh
        fault_management/include/fault_function_parameter.hh
        fault_management/include/fault_manager.hh
        fault_management/include/fault_overwrite.hh
        fault_management/include/fault_random_walk.hh
        fault_management/include/fault_scale.hh
        fault_management/include/fault_stale.hh
        fault_management/include/fault_white_noise.hh
        fault_management/include/independent_variable.hh
        fault_management/include/rand_number.hh
        fault_management/include/trigger.hh
        fault_management/include/trigger_group.hh
        fault_management/include/untyped_variable.hh
        finite_difference/include/finite_difference.hh
        math_utils/include/ellipsoid_intersection.hh
        math_utils/include/math_utils.hh
        math_utils/include/math_utils_private.hh
        math_utils/include/quadratic_solver.hh
        math_utils/include/std_array_ops.hh
        polygon_enclosure/include/polygon_enclosure.hh
        polygon_enclosure/include/polygon_enclosure_sphere.hh
        sim_speed_monitor/include/sim_speed_monitor.hh
        subscriptions/include/subscriptions.hh
        table_interp_cpp/include/abstract_table_lookup.hh
        table_interp_cpp/include/generic_multi_input_table.hh
        table_interp_cpp/include/generic_single_input_table.hh
        table_interp_cpp/include/quaternion_spherical_interpolator.hh
        table_interp_cpp/include/simple_table_lookup.hh
        table_interp_cpp/include/single_input_table_for_angles.hh
        table_interp_cpp/include/single_input_table_for_quaternions.hh
        table_interp_cpp/include/single_input_table_var_with_deriv.hh
        table_interp_cpp/include/table_independent_variable.hh
        table_interp_cpp/include/table_lookup__transpose_data.hh
        table_interp_cpp/include/table_lookup_set.hh
        table_interp_cpp/include/table_type_defs.hh
        trick_logging/include/trick_logging.hh
        xml_helper/include/xml_helper.hh

    SOURCES
        bin_counter/src/bin_counter.cc
        bin_counter/src/proximity_counter.cc
        bin_counter/src/target_counter.cc
        cml_message/src/cml_message.cc
        constraint_check/src/constraint.cc
        constraint_check/src/constraint_set.cc
        constraint_check/src/constraint_test.cc
        double_to_words/src/convert_double_to_uint_words.cc
        env_utils/src/env_utils.cc
        fault_arch/src/sSensorFaults.cc
        fault_management/src/fault.cc
        fault_management/src/fault_function.cc
        fault_management/src/fault_function_parameter.cc
        fault_management/src/fault_manager.cc
        fault_management/src/fault_overwrite.cc
        fault_management/src/independent_variable.cc
        fault_management/src/rand_number.cc
        fault_management/src/trigger_group.cc
        finite_difference/src/finite_difference.cc
        math_utils/src/math_utils.cc
        math_utils/src/quadratic_solver.cc
        subscriptions/src/subscriptions.cc
        table_interp_cpp/src/abstract_table_lookup.cc
        table_interp_cpp/src/generic_multi_input_table.cc
        table_interp_cpp/src/generic_single_input_table.cc
        table_interp_cpp/src/quaternion_spherical_interpolator.cc
        table_interp_cpp/src/simple_table_lookup.cc
        table_interp_cpp/src/single_input_table_for_angles.cc
        table_interp_cpp/src/single_input_table_for_quaternions.cc
        table_interp_cpp/src/single_input_table_var_with_deriv.cc
        table_interp_cpp/src/table_independent_variable.cc
        table_interp_cpp/src/table_lookup__transpose_data.cc
        table_interp_cpp/src/table_lookup_set.cc
        xml_helper/src/xml_helper.cc
)

target_link_libraries(cml_utilities PUBLIC LibXml2::LibXml2)

include(AddCMLTests)
add_cml_tests(
    NAME
        utilities

    SOURCES
        constraint_check/test/constraint_class_test.cc
        constraint_check/test/constraint_set_test.cc
        constraint_check/test/constraint_test_instant_violation_test.cc
        constraint_check/test/constraint_test_timed_violation_test.cc
        constraint_check/test/threshold_constraint_test.cc
        constraint_check/test/valset_constraint_test.cc
        cml_message/test/cml_message_test.cc
        double_to_words/test/convert_double_to_words_test.cc
        env_utils/test/env_utils_test.cc
        math_utils/test/ellipsoid_intersection_test.cc
        math_utils/test/math_utils_cholesky_decomposition_test.cc
        math_utils/test/math_utils_frame_transformations_test.cc
        math_utils/test/math_utils_linear_algebra_test.cc
        math_utils/test/math_utils_numerical_methods_test.cc
        math_utils/test/math_utils_protection_methods_test.cc
        math_utils/test/quadratic_solver_test.cc
        math_utils/test/std_array_ops_test.cc
        table_interp_cpp/test/table_independent_variable_test.cc
)
