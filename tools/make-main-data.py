"""Generate Main data, Server startup data, and Main or Server zero-filled views."""
from pathlib import Path
import argparse
import hashlib
import json
import struct
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
DIGEST = 'abe08ca80b2eb94e571a2e5228a5f16cf226c140a5fbca0e9a893e6a2d43a6f2'
SERVER_DIGEST = 'db361c557645bbf69bbf2805041c5d96626ad3733740a8968b9d6ba596663898'
SERVER_ZERO_START = 0x760000
SERVER_ZERO_OWNER = '?server_zero_state_00760000@server@nr2003@@3PAEA'
SERVER_CAR_CONFIG_ACTIVE = 0x893628
BASE = 0x400000
TABLE = 0x6ffaf0
DELETE = 0x6c8243
CODE_SYMBOL = '?delete_game_view_type_info_006c8243@core@nr2003@@YIPAXPAX0I@Z'
VIEWS = {
    TABLE: 'game_view_type_info_table_006ffaf0',
    0x7570d0: 'game_view_completion_base_type_007570d0',
    0x7571b0: 'game_view_queue_fast_completion_type_007571b0',
}
NAME_BYTES = {0x7570d0: 69, 0x7571b0: 87}
PIT_TABLE = 0x6f5388
PIT_CODE = (
    (0x535d80, '?entry_00535d80@PitLaneSegment@physics@nr@@QAEPAMH@Z'),
    (0x535da0, '?distance_00535da0@PitLaneSegment@physics@nr@@QAEMH@Z'),
    (0x535db0, '?refresh_pit_lane_segment_00535db0@physics@nr@@YIXPAUPitLaneSegment@12@@Z'),
    (0x535d00, '?capacity_00535d00@PitLaneSegment@physics@nr@@QAEHXZ'),
    (0x535d10, '?reset_00535d10@PitLaneSegment@physics@nr@@QAEXXZ'),
)
PIT_VIEW = '?pit_lane_segment_table_006f5388@physics@nr@@3PAPAXA'
CATEGORY_TABLE = 0x6f6d8c
CATEGORY_CODE = (
    (0x599630, '?points_00599630@CategoryState@core@nr2003@@QAEHHHHH@Z'),
    (0x599610, '?current_points_00599610@CategoryState@core@nr2003@@QAEHHHH@Z'),
    (0x5995e0, '?value_005995e0@CategoryState@core@nr2003@@QAEHH@Z'),
    (0x5995d0, '?current_value_005995d0@CategoryState@core@nr2003@@QAEHXZ'),
    (0x599690, '?position_points_00599690@CategoryState@core@nr2003@@QAEHHH@Z'),
    (0x5996b0, '?bonus_points_005996b0@CategoryState@core@nr2003@@QAEHHH@Z'),
    (0x5996d0, '?flag_points_005996d0@CategoryState@core@nr2003@@QAEHHH@Z'),
    (0x5996f0, '?valid_category_005996f0@CategoryState@core@nr2003@@QAEHH@Z'),
    (0x599710, '?valid_position_00599710@CategoryState@core@nr2003@@QAEHH@Z'),
)
CATEGORY_VIEW = '?category_table_006f6d8c@core@nr2003@@3PAPAXA'
RECORDING_DIRECTION = 0x75012f
RECORDING_DIRECTION_VIEW = '?recording_copy_direction_0075012f@network@nr2003@@3PAEA'
LAYOUT_COLOR_FORMAT = 0x755e44
LAYOUT_COLOR_FORMAT_VIEW = '?layout_color_format_00755e44@menus@nr2003@@3QBDB'
SERVER_MODEL_INTERFACES = 0xc12030
SERVER_MODEL_INTERFACES_VIEW = '?server_model_interfaces_00c12030@core@nr2003@@3PAEA'
RECORDING_HISTORY_TICKS = (0x7522b0, 0x7522bc)
RECORDING_PRIME_START = 0x71f908
RECORDING_PRIME_END = 0x721644
MODEL_BANK_TABLE = 0x7216d8
MODEL_BANK_DESCRIPTOR = 0x763780
MODEL_BANK_VIEW = '?model_bank_descriptors_007216d8@graphics@nr2003@@3PAEA'
MODEL_BANK_DESCRIPTOR_VIEW = '?model_bank_default_descriptor_00763780@graphics@nr2003@@3PAEA'
FOREGROUND_CLASS_TABLE = 0x72233c
FOREGROUND_CLASS_VIEW = '?foreground_class_slots_0072233c@core@nr2003@@3PAEA'
SESSION_DEFAULTS = 0x7336e8
SESSION_FORMATS = 0x733254
SESSION_DEFAULTS_SIZE = 0x734254 - SESSION_DEFAULTS
SERVER_SESSION_FORMATS = (
    (0x733254, 'session_speed_key_format'),
    (0x733260, 'session_speed_section'),
    (0x733268, 'session_speed_filename'),
    (0x733278, 'session_speed_scan_format'),
    (0x73327c, 'session_system_key_format'),
    (0x733288, 'session_system_section'),
    (0x733290, 'session_system_filename'),
    (0x7332a0, 'session_system_scan_format'),
)
TRACK_MODEL_OUTPUTS = 0x749468
# Main read-only x87 operands: address, C++ view, namespace, and operand width.
MAIN_X87_LITERALS = (
    (0x6e9810, 'track_pair_scale_006e9810', 'core@nr2003', 4),
    (0x6e9814, 'track_pair_small_006e9814', 'core@nr2003', 4),
    (0x6e9818, 'model_prepare_numerator_006e9818', 'core@nr2003', 4),
    (0x6e9820, 'track_pair_braking_base_006e9820', 'core@nr2003', 4),
    (0x6e9828, 'track_pair_braking_scale_006e9828', 'core@nr2003', 4),
    (0x6ea448, 'track_pair_three_006ea448', 'core@nr2003', 4),
    (0x6ea450, 'track_pair_two_006ea450', 'core@nr2003', 4),
    (0x6ea488, 'track_child_blend_limit_006ea488', 'core@nr2003', 4),
    (0x6ea498, 'track_curve_negative_limit_006ea498', 'core@nr2003', 4),
    (0x6ea49c, 'track_pair_cap_006ea49c', 'core@nr2003', 4),
    (0x6ea500, 'track_pair_rate_006ea500', 'core@nr2003', 4),
    (0x6ea510, 'preparation_literal_006ea510', 'network@nr2003', 4),
    (0x6ea61c, 'track_child_update_speed_limit_006ea61c', 'core@nr2003', 4),
    (0x6ea620, 'track_response_power_scale_006ea620', 'core@nr2003', 4),
    (0x6ea628, 'track_child_speed_bias_006ea628', 'core@nr2003', 4),
    (0x6ea68c, 'track_initial_power_scale_006ea68c', 'core@nr2003', 4),
    (0x6ec748, 'track_path_constant_006ec748', 'physics@nr', 4),
    (0x6ed020, 'track_finish_floor_006ed020', 'core@nr2003', 4),
    (0x6ed070, 'model_prepare_history_scale_006ed070', 'core@nr2003', 4),
    (0x6ed078, 'track_curve_power_exponent_006ed078', 'core@nr2003', 8),
    (0x6ed740, 'track_child_update_power_scale_006ed740', 'core@nr2003', 4),
    (0x6ee350, 'session_engine_response_bias_006ee350', 'core@nr2003', 4),
    (0x6ee370, 'track_pair_mode_base_006ee370', 'core@nr2003', 4),
    (0x6ee398, 'model_render_constant_006ee398', 'network@nr2003', 4),
    (0x6ee4d0, 'preparation_literal_006ee4d0', 'network@nr2003', 4),
    (0x6ee584, 'preparation_literal_006ee584', 'network@nr2003', 4),
    (0x6ee5b0, 'track_path_constant_006ee5b0', 'physics@nr', 4),
    (0x6ee5e0, 'track_response_baseline_006ee5e0', 'core@nr2003', 4),
    (0x6ee728, 'session_engine_scale_006ee728', 'core@nr2003', 8),
    (0x6eebb8, 'track_path_constant_006eebb8', 'physics@nr', 4),
    (0x6ef678, 'track_finish_limit_006ef678', 'core@nr2003', 4),
    (0x6ef688, 'track_initial_power_006ef688', 'core@nr2003', 8),
    (0x6ef7b0, 'session_configuration_speed_scale_006ef7b0', 'core@nr2003', 8),
    (0x6ef808, 'session_engine_scale_006ef808', 'core@nr2003', 8),
    (0x6efe48, 'track_child_update_speed_bias_006efe48', 'core@nr2003', 4),
    (0x6efe80, 'preparation_literal_006efe80', 'network@nr2003', 4),
    (0x6f0e78, 'preparation_literal_006f0e78', 'network@nr2003', 4),
    (0x6f4094, 'track_path_constant_006f4094', 'physics@nr', 4),
    (0x6f4098, 'track_path_constant_006f4098', 'physics@nr', 4),
    (0x6f40a8, 'track_path_constant_006f40a8', 'physics@nr', 4),
    (0x6f40ac, 'track_path_constant_006f40ac', 'physics@nr', 4),
    (0x6f40b0, 'track_path_divisor_006f40b0', 'physics@nr', 4),
    (0x6f40c0, 'track_path_constant_006f40c0', 'physics@nr', 8),
    (0x6f40c8, 'track_path_constant_006f40c8', 'physics@nr', 8),
    (0x6f40d0, 'track_path_constant_006f40d0', 'physics@nr', 8),
    (0x6f40d8, 'track_path_constant_006f40d8', 'physics@nr', 8),
    (0x6f40e0, 'track_path_constant_006f40e0', 'physics@nr', 8),
    (0x6f40e8, 'track_path_constant_006f40e8', 'physics@nr', 8),
    (0x6f40f0, 'track_path_constant_006f40f0', 'physics@nr', 8),
    (0x6f40f8, 'track_path_constant_006f40f8', 'physics@nr', 8),
    (0x6f4100, 'track_path_constant_006f4100', 'physics@nr', 8),
    (0x6f4108, 'track_path_constant_006f4108', 'physics@nr', 4),
    (0x6f410c, 'track_child_forward_scale_006f410c', 'core@nr2003', 4),
    (0x6f4110, 'track_path_constant_006f4110', 'physics@nr', 4),
    (0x6f4114, 'track_path_constant_006f4114', 'physics@nr', 4),
    (0x6f4118, 'track_path_constant_006f4118', 'physics@nr', 4),
    (0x6f411c, 'track_path_constant_006f411c', 'physics@nr', 4),
    (0x6f4120, 'track_path_constant_006f4120', 'physics@nr', 8),
    (0x6f4128, 'track_path_constant_006f4128', 'physics@nr', 4),
    (0x6f4130, 'track_path_constant_006f4130', 'physics@nr', 4),
    (0x6f4134, 'track_path_constant_006f4134', 'physics@nr', 4),
    (0x6f4138, 'track_path_constant_006f4138', 'physics@nr', 8),
    (0x6f4140, 'track_path_constant_006f4140', 'physics@nr', 8),
    (0x6f4148, 'track_path_constant_006f4148', 'physics@nr', 4),
    (0x6f4150, 'track_path_constant_006f4150', 'physics@nr', 8),
    (0x6f4158, 'track_path_constant_006f4158', 'physics@nr', 4),
    (0x6f415c, 'track_path_constant_006f415c', 'physics@nr', 4),
    (0x6f4160, 'track_path_constant_006f4160', 'physics@nr', 4),
    (0x6f4164, 'track_pair_grip_006f4164', 'core@nr2003', 4),
    (0x6f4168, 'track_child_backward_scale_006f4168', 'core@nr2003', 4),
    (0x6f4738, 'controller_query_scale_006f4738', 'core@nr2003', 4),
    (0x6f4988, 'track_child_update_speed_margin_006f4988', 'core@nr2003', 4),
    (0x6f49ac, 'track_response_limit_scale_006f49ac', 'core@nr2003', 4),
    (0x6f49b0, 'track_curve_overlap_scale_006f49b0', 'core@nr2003', 4),
    (0x6f49d8, 'track_notify_speed_limit_006f49d8', 'core@nr2003', 4),
    (0x6f49e4, 'track_notify_speed_bias_006f49e4', 'core@nr2003', 4),
    (0x6f4a98, 'track_path_constant_006f4a98', 'physics@nr', 4),
    (0x6f4aa8, 'track_path_constant_006f4aa8', 'physics@nr', 4),
    (0x6f50d0, 'track_path_constant_006f50d0', 'physics@nr', 8),
    (0x6f50d8, 'track_path_constant_006f50d8', 'physics@nr', 8),
    (0x6f50e0, 'track_path_constant_006f50e0', 'physics@nr', 4),
    (0x6f50e4, 'track_path_constant_006f50e4', 'physics@nr', 4),
    (0x6f5134, 'track_frame_height_bias_006f5134', 'core@nr2003', 4),
    (0x6f5148, 'model_prepare_bias_006f5148', 'core@nr2003', 4),
    (0x6f514c, 'track_neighbor_distance_006f514c', 'core@nr2003', 4),
    (0x6f5150, 'track_neighbor_speed_scale_006f5150', 'core@nr2003', 4),
    (0x6f5168, 'track_pair_gate_scale_006f5168', 'core@nr2003', 4),
    (0x6f516c, 'track_pair_gate_speed_006f516c', 'core@nr2003', 4),
    (0x6f5174, 'track_notify_time_006f5174', 'core@nr2003', 4),
    (0x6f5178, 'track_pair_gate_time_006f5178', 'core@nr2003', 4),
    (0x6f517c, 'track_pair_gate_positive_006f517c', 'core@nr2003', 4),
    (0x6f5180, 'track_pair_gate_negative_006f5180', 'core@nr2003', 4),
    (0x6f5184, 'track_neighbor_lateral_006f5184', 'core@nr2003', 4),
    (0x6f5188, 'track_curve_power_bias_006f5188', 'core@nr2003', 4),
    (0x6f518c, 'track_curve_power_scale_006f518c', 'core@nr2003', 4),
    (0x6f5190, 'track_curve_power_limit_006f5190', 'core@nr2003', 4),
    (0x6f5194, 'track_curve_limit_scale_006f5194', 'core@nr2003', 4),
    (0x6f5198, 'track_curve_limit_bias_006f5198', 'core@nr2003', 4),
    (0x6f519c, 'track_curve_brake_scale_006f519c', 'core@nr2003', 4),
    (0x6f51a0, 'track_pair_blend_scale_006f51a0', 'core@nr2003', 4),
    (0x6f51a4, 'track_pair_blend_upper_006f51a4', 'core@nr2003', 4),
    (0x6f51a8, 'track_pair_limit_floor_006f51a8', 'core@nr2003', 4),
    (0x6f51ac, 'track_pair_limit_scale_006f51ac', 'core@nr2003', 4),
    (0x6f51b0, 'track_pair_limit_upper_006f51b0', 'core@nr2003', 4),
    (0x6f51b4, 'track_pair_limit_lower_006f51b4', 'core@nr2003', 4),
    (0x6f51b8, 'track_pair_mode_scale_006f51b8', 'core@nr2003', 4),
    (0x6f51bc, 'track_pair_mode_bias_006f51bc', 'core@nr2003', 4),
    (0x6f51c0, 'track_pair_mode_cap_006f51c0', 'core@nr2003', 4),
    (0x6f51c4, 'track_pair_mode_offset_006f51c4', 'core@nr2003', 4),
    (0x6f51c8, 'track_finish_scale_006f51c8', 'core@nr2003', 4),
    (0x6f51cc, 'track_finish_span_006f51cc', 'core@nr2003', 4),
    (0x6f51d0, 'track_initial_bank_scale_006f51d0', 'core@nr2003', 4),
    (0x6f51d4, 'track_frame_speed_scale_006f51d4', 'core@nr2003', 4),
    (0x6f51d8, 'track_frame_angle_scale_006f51d8', 'core@nr2003', 4),
    (0x6f51dc, 'track_reset_projection_scale_006f51dc', 'core@nr2003', 4),
    (0x6f51e4, 'track_pose_roll_scale_006f51e4', 'core@nr2003', 4),
    (0x6f51e8, 'track_pose_pitch_scale_006f51e8', 'core@nr2003', 4),
    (0x6f51ec, 'track_reset_angle_limit_006f51ec', 'core@nr2003', 4),
    (0x6f51f0, 'track_reset_channel_scale_006f51f0', 'core@nr2003', 4),
    (0x6f5244, 'track_response_minimum_006f5244', 'core@nr2003', 4),
    (0x6f5254, 'track_response_cell_limit_006f5254', 'core@nr2003', 4),
    (0x6f5258, 'track_response_index_scale_006f5258', 'core@nr2003', 4),
    (0x6f525c, 'track_response_time_006f525c', 'core@nr2003', 4),
    (0x6f5260, 'track_child_blend_scale_006f5260', 'core@nr2003', 4),
    (0x6f5264, 'track_child_blend_bias_006f5264', 'core@nr2003', 4),
    (0x6f5268, 'track_child_power_scale_006f5268', 'core@nr2003', 8),
    (0x6f5270, 'track_child_wrap_scale_006f5270', 'core@nr2003', 4),
    (0x6f5274, 'track_child_update_back_006f5274', 'core@nr2003', 4),
    (0x6f5278, 'track_child_update_time_scale_006f5278', 'core@nr2003', 4),
    (0x6f527c, 'track_child_update_front_006f527c', 'core@nr2003', 4),
    (0x6f52b8, 'track_rank_forward_limit_006f52b8', 'core@nr2003', 4),
    (0x6f52bc, 'track_rank_lateral_bias_006f52bc', 'core@nr2003', 4),
    (0x6f52c0, 'track_rank_position_bias_006f52c0', 'core@nr2003', 4),
    (0x6f52c4, 'track_response_step_bias_006f52c4', 'core@nr2003', 4),
    (0x6f52c8, 'track_response_negative_scale_006f52c8', 'core@nr2003', 4),
    (0x6f52cc, 'track_response_positive_scale_006f52cc', 'core@nr2003', 4),
    (0x6f52d0, 'track_response_power_second_006f52d0', 'core@nr2003', 4),
    (0x6f52d4, 'track_response_power_first_006f52d4', 'core@nr2003', 4),
    (0x6f52d8, 'track_response_power_bias_006f52d8', 'core@nr2003', 4),
    (0x6f52dc, 'track_response_deposit_limit_006f52dc', 'core@nr2003', 4),
    (0x6f52e0, 'track_response_boundary_bias_006f52e0', 'core@nr2003', 4),
    (0x6f53b8, 'session_configuration_level_scale_006f53b8', 'core@nr2003', 4),
    (0x6f5878, 'track_frame_damage_limit_006f5878', 'core@nr2003', 4),
    (0x6f587c, 'track_frame_damage_scale_006f587c', 'core@nr2003', 4),
    (0x6f590c, 'preparation_literal_006f590c', 'network@nr2003', 4),
    (0x6f5950, 'model_render_constant_006f5950', 'network@nr2003', 4),
    (0x6f5d00, 'model_render_constant_006f5d00', 'network@nr2003', 4),
    (0x6f5d1c, 'preparation_literal_006f5d1c', 'network@nr2003', 4),
    (0x6f5e24, 'model_render_constant_006f5e24', 'network@nr2003', 4),
    (0x6f5e40, 'preparation_literal_006f5e40', 'network@nr2003', 4),
    (0x6f5e44, 'preparation_literal_006f5e44', 'network@nr2003', 4),
    (0x6f5e48, 'preparation_literal_006f5e48', 'network@nr2003', 4),
    (0x6f5e4c, 'preparation_literal_006f5e4c', 'network@nr2003', 4),
    (0x6f5e50, 'preparation_literal_006f5e50', 'network@nr2003', 4),
    (0x6f5e54, 'preparation_literal_006f5e54', 'network@nr2003', 4),
    (0x6f5e58, 'preparation_literal_006f5e58', 'network@nr2003', 4),
    (0x6f5e5c, 'preparation_literal_006f5e5c', 'network@nr2003', 4),
    (0x6f5e60, 'preparation_literal_006f5e60', 'network@nr2003', 4),
    (0x6f5e64, 'preparation_literal_006f5e64', 'network@nr2003', 4),
    (0x6f6094, 'contact_track_limit_006f6094', 'core@nr2003', 4),
    (0x6f6ea0, 'short_model_literal_006f6ea0', 'core@nr2003', 4),
    (0x6f6ea4, 'short_model_literal_006f6ea4', 'core@nr2003', 4),
    (0x6f6f14, 'track_reset_literal_006f6f14', 'core@nr2003', 4),
    (0x6f6f18, 'track_reset_literal_006f6f18', 'core@nr2003', 4),
    (0x6f6f1c, 'track_reset_literal_006f6f1c', 'core@nr2003', 4),
    (0x6f6f74, 'session_engine_response_drag_006f6f74', 'core@nr2003', 4),
    (0x6f6f78, 'session_engine_response_scale_006f6f78', 'core@nr2003', 4),
    (0x6f6f7c, 'session_engine_response_input_006f6f7c', 'core@nr2003', 4),
    (0x6f6f84, 'session_engine_level_bias_006f6f84', 'core@nr2003', 4),
    (0x6f6f88, 'session_engine_probability_006f6f88', 'core@nr2003', 8),
    (0x6f73a4, 'contact_prepare_bias_006f73a4', 'core@nr2003', 4),
    (0x6f73b8, 'contact_prepare_scale_006f73b8', 'core@nr2003', 4),
)
CAR_CONFIG_RECORDS = 0x723550
CAR_CONFIG_MAP = 0x725ab8
CAR_CONFIG_ACTIVE = 0x8945b8
CAR_CONFIG_ACTIVE_VIEW = '?active_car_configuration_008945b8@core@nr2003@@3PAEA'
CAR_TEMPLATE_RECORDS = 0x6eeca8
CAR_TEMPLATE_MAP = 0x6ef3a8
CAR_TEMPLATE_DIRECTORY = 0x727280


def generate(stock, output, module='main'):
    raw = stock.read_bytes()
    server = module == 'server'
    digest = SERVER_DIGEST if server else DIGEST
    if hashlib.sha256(raw).hexdigest() != digest:
        raise ValueError(f'The original {module.title()} image does not match the recovered bytes.')
    output = output.resolve()
    roots = ('.local/server-build',) if server else ('.local', 'build')
    if not any(output.is_relative_to((ROOT / name).resolve()) for name in roots):
        raise ValueError(f'Keep generated original data under {" or ".join(roots)}.')
    pe, = struct.unpack_from('<I', raw, 60)
    machine, count = struct.unpack_from('<HH', raw, pe + 4)
    optional_size, = struct.unpack_from('<H', raw, pe + 20)
    if machine != 0x14c or struct.unpack_from('<H', raw, pe + 24)[0] != 0x10b:
        raise ValueError('Expected the original i386 PE32 image.')
    sections = [struct.unpack_from('<8sIIII', raw, pe + 24 + optional_size + 40 * i)
                for i in range(count)]

    def read(address, size, *, writable=None):
        rva = address - BASE
        for index, (_, _, start, stored, offset) in enumerate(sections):
            if start <= rva and rva + size <= start + stored:
                if writable is not None:
                    flags, = struct.unpack_from('<I', raw, pe + 24 + optional_size + 40 * index + 36)
                    expected = 0xc0000000 if writable else 0x40000000
                    if flags & 0xc0000000 != expected:
                        raise ValueError(f'Original range has unexpected protection: {address:08X}+{size:X}')
                return raw[offset + rva - start:offset + rva - start + size]
        raise ValueError(f'Original range is not file-backed: {address:08X}+{size:X}')

    if server:
        lines = [
            '// Generated private Server startup data.',
            '#include <cstdint>',
            'static_assert(sizeof(void*) == 4);',
        ]
        owners, fixups, views = [], [], []
        add_recording_prime(read, lines, owners, module)
        add_session_defaults(read, lines, owners, views, module)
        formats = read(SESSION_FORMATS, 0x7332f8 - SESSION_FORMATS, writable=True)
        format_owner = '_server_session_formats'
        lines.extend([
            '#pragma section(".sses$s", read, write)',
            'extern "C" __declspec(allocate(".sses$s")) __declspec(align(4))',
            f'char server_session_formats[{len(formats)}] = {{',
            *('    ' + ', '.join(f'0x{byte:02x}' for byte in formats[pos:pos + 16]) + ','
              for pos in range(0, len(formats), 16)),
            '};',
        ])
        owners.append(dict(name=format_owner, bytes=len(formats), section='.sses$s',
                           native_address=SESSION_FORMATS, writable=True))
        views.extend(dict(name=f'?{name}_{address:08x}@server@nr2003@@3QBDB',
                          owner=format_owner, offset=address - SESSION_FORMATS, bytes=0)
                     for address, name in SERVER_SESSION_FORMATS)
        step_address = 0x74eddc
        step, = struct.unpack('<I', read(step_address, 4, writable=True))
        lines.extend([
            '#pragma section(".srec$s", read, write)',
            'extern "C" {',
            '__declspec(allocate(".srec$s"))',
            f'std::uint32_t server_recorded_bank_step = 0x{step:08x}u;',
            '}',
        ])
        owners.append(dict(name='_server_recorded_bank_step', bytes=4, section='.srec$s',
                           native_address=step_address, writable=True))
        views.append(dict(name='?recorded_bank_step_0074eddc@server@nr2003@@3IA',
                          owner='_server_recorded_bank_step', offset=0, bytes=4))
        save_paths_address = 0x72d1a0
        save_paths = read(save_paths_address, 0x14, writable=True)
        lines.extend([
            '#pragma section(".spsave", read, write)',
            'extern "C" {',
            '__declspec(allocate(".spsave")) __declspec(align(4))',
            'char server_player_save_paths_0072d1a0[0x14] = {',
            '    ' + ', '.join(f'0x{byte:02x}' for byte in save_paths),
            '};',
            '}',
        ])
        owners.append(dict(name='_server_player_save_paths_0072d1a0', bytes=len(save_paths),
                           section='.spsave', native_address=save_paths_address, writable=True))
        scope = 'Bounded Server recorder seed, bank step, session defaults, player save paths, and car profiles; no full initialized prefix or final PE placement.'
    else:
        lines, owners, fixups, views = generate_main_windows(read, sections, raw, pe, optional_size)
        scope = 'Bounded RTTI, pit and category windows, recording values, layout color format, background configuration names, model banks, class slots, session defaults, track model data, model row threshold and car profiles; no full initialized prefix or final PE placement.'
    add_track_path_tables(read, lines, owners, fixups, views, module)
    if not server:
        add_main_track_runtime_data(read, lines, owners, fixups, views)
        add_main_flagger_data(read, lines, owners, fixups, views)
        add_main_protocol_status(read, lines, owners)
        scope += ' Includes the writable worker status strings and the recovered lookup map.'
        add_main_time_locale_data(read, lines, owners, fixups)
        scope += ' Includes the initialized Main CRT time locale and its literal windows.'
    scope += ' Includes the native track path tables.'
    add_car_windows(read, lines, owners, fixups, views, module)
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_text('\n'.join(lines) + '\n', encoding='utf-8')
    facts = dict(original_sha256=digest,
                 generated_sha256=hashlib.sha256(output.read_bytes()).hexdigest(),
                 owners=owners, fixups=fixups, views=views,
                 readonly_bytes=sum(row['bytes'] for row in owners if not row['writable']),
                 writable_bytes=sum(row['bytes'] for row in owners if row['writable']),
                 scope=scope)
    output.with_suffix('.layout.json').write_text(json.dumps(facts, indent=2) + '\n', encoding='utf-8')
    return facts


# Main 00696800. Each run starts at a signed status and lists offsets from 00759300.
# The canonical signed-status/VA pairs are checked below against the native audit.
PROTOCOL_STATUS_RUNS = (
    (-2999, '22e8'),
    (-2903, '230c'),
    (-2900, '2340'),
    (-2818, '2368 2390 23b4 23d4 23f8 2414 2438 2458 2478 24a0 24c8 24e4 2500 2520'
            ' 2538 2558 22d0 2044 205c'),
    (-2617, '2074 209c 20c4 20e8 2110 212c 2154 2178 2198 21bc 21e0 2208 2230 2250'
            ' 2274 2294 22b4 2020'),
    (-2552, '1aa0 1ac0 1aec 1b10 1b34 1b50 1b7c 1ba8 1bd4 1c00 1c2c 1c48 1c64 1c84'
            ' 1cac 1cd0 1cfc 1d1c 1d3c'),
    (-2532, '1d58 1d7c 1d9c 1dc8 1de8 1e10 1e30 1e58 1e7c 1ea0 1ec4 1ee8 1f04 1f28'
            ' 1f48 1f68 1f8c 1fb4 1fdc 1ffc 1a80 18bc 18e0 1904 1928 194c 196c 1998'
            ' 19bc 19e4 1a0c 1a34 1a58'),
    (-1902, '189c 1860 1880 1844'),
    (-1515, '182c 1810 17c0 17d8 17f4 17a4 16f0 170c 1728 1740 175c 1774 178c 16d8'
            ' 16a4 16bc 1688'),
    (-1224, '1660 163c 15ec 1600 161c 15d0 1508 1524 1544 1560 157c 159c 15b8 14f0'
            ' 13b4 13d0 13e8 1404 1420 143c 1458 1470 148c 14a4 14c0 14d8'),
    (-20, '138c 1164 1188 11a8 11c4 11e0 1204 1224 1244 1260 1278 1294 12b0 12cc'
          ' 12e8 1308 1324 1344 135c 1378 1158'),
    (10004, '114c'),
    (10009, '1140'),
    (10013, '1130 1120'),
    (10022, '1110'),
    (10024, '1100'),
    (10035, '10ec 10d8 10c8 10b8 10a4 1094 1080 106c 1054 103c 1028 1014 1000 0fec'
            ' 0fd8 0fc8 0fb4 0fa4 0f90 0f7c 0f6c 0f5c 0f4c 0f3c 0f28 0f18 0f04 0ef8'
            ' 0ee4 0ed4 0ec0 0eb0 0ea0 0e90 0e80 0e70 0e60'),
    (10091, '0e4c 0e34 0e0c'),
    (10101, '0e24'),
    (100000, '0e00 0df4 0de8 0dd8 0dd0 0db8 0da4 0d90 0d78 0d5c 0d40 0d2c 0d14 0d04'
             ' 0cf0 0ce4 0ccc 0cac 0c8c 0c6c 0c48 0c30 0c10 0bf4 0bd0 0bb0 0b84 0b54'
             ' 0b24 0aec 0ab4 0a88 0a5c 0a30 0a04 09dc 09b4 0990 096c 094c 0924 0900'
             ' 08d8 08b4 0890 086c 0844 0818 07ec 07b8 0784 0754 0730 070c 06f0 06d0'
             ' 06b0 0690 0674 0660 064c 0628 060c 05f0 05d0 05b4 0594 0574 0554 0534'
             ' 0510 04f4 04cc 04ac 048c 0470 0450 0430 0410 03e8 03c0 0398 0378 0358'
             ' 0330 0310 02f0 02c4 02a0 0270 0258 0244 0228 0210 01fc 01e4 01c8 01b4'
             ' 01a0 0188 0170 0154 0134 0114 00f4 00d8 00b8 0094 0074 0058 003c 0020'),
)


def add_main_protocol_status(read, lines, owners):
    start, end = 0x759300, 0x75b872
    data = read(start, end - start, writable=True)
    if (data[:0x20] != b'DBProxyServ_GameSpecificError%d\0'
            or hashlib.sha256(data[0x20:]).hexdigest() !=
            '7590b34946046fcc4ea25cf2646090be1325d3e2a455b7d2a3df8009d4f04b8d'):
        raise ValueError('The native Main worker status strings changed.')

    starts, indices, offsets = [], [0], []
    pairs = bytearray()
    for first, row in PROTOCOL_STATUS_RUNS:
        run = [int(value, 16) for value in row.split()]
        starts.append(first)
        offsets.extend(run)
        indices.append(len(offsets))
        for index, offset in enumerate(run):
            pairs.extend(struct.pack('<iI', first + index, start + offset))
    if ((len(starts), len(offsets)) != (20, 319) or
            hashlib.sha256(pairs).hexdigest() !=
            'd7a89f5fa037e56cd430cd6e1044ff63bb8ef20e34b1ddcaff652bd9221cea57'):
        raise ValueError('The recovered Main worker status map changed.')

    def emit(section, kind, name, values, writable):
        access = 'read, write' if writable else 'read'
        lines.extend((
            f'#pragma section("{section}", {access})',
            f'extern "C" __declspec(allocate("{section}"))',
            f'{kind} main_protocol_status_{name}[{len(values)}] = {{',
            *('    ' + ', '.join(values[pos:pos + 16]) + ',' for pos in range(0, len(values), 16)),
            '};',
        ))

    emit('.mpst$w', 'char', 'text_00759300',
         [f'0x{byte:02x}' if byte < 0x80 else f'static_cast<char>(0x{byte:02x})' for byte in data],
         writable=True)
    owners.append(dict(name='_main_protocol_status_text_00759300', bytes=len(data),
                       section='.mpst$w', native_address=start, writable=True))
    emit('.mprd', 'const std::int32_t', 'run_starts', [str(value) for value in starts],
         writable=False)
    emit('.mprd', 'const std::uint16_t', 'run_indices', [str(value) for value in indices],
         writable=False)
    emit('.mprd', 'const std::uint16_t', 'string_offsets', [f'0x{value:04x}' for value in offsets],
         writable=False)


def add_track_path_tables(read, lines, owners, fixups, views, module):
    server = module == 'server'
    namespace = 'server@nr2003' if server else 'physics@nr'
    suffix = '.spt$' if server else '.mpt$'
    mode_address = 0x71d7f4 if server else 0x71e7f4
    names_address = 0x748458 if server else 0x7493f0
    directory_address = 0x7484f4 if server else 0x74948c
    extension_address = 0x7484fc if server else 0x749494

    def add_view(name, owner, offset=0, scope=namespace, kind='PAEA'):
        views.append(dict(name=f'?{name}@{scope}@@3{kind}', owner=owner, offset=offset, bytes=0))

    def add_data(name, tag, address, size, writable=True, width=1, *,
                 scope=namespace, kind=None, publish=True):
        identifier = f'{module}_{name}'
        # COFF merges $ subsections by base name, so keep readonly Server data out of .spt.
        section = ('.rdata$spt' if server and not writable else suffix) + tag
        protection = 'read, write' if writable else 'read'
        qualifier = '' if writable else 'const '
        data = read(address, size, writable=writable)
        lines.extend((
            f'#pragma section("{section}", {protection})',
            f'extern "C" __declspec(allocate("{section}")) __declspec(align(4))',
            f'{qualifier}std::uint{8 * width}_t {identifier}[{size // width}] = {{',
        ))
        for start in range(0, size, 16):
            words = [int.from_bytes(data[pos:pos + width], 'little')
                     for pos in range(start, min(start + 16, size), width)]
            lines.append('    ' + ', '.join(f'0x{word:0{2 * width}x}' for word in words) + ',')
        lines.append('};')
        owner = '_' + identifier
        owners.append(dict(name=owner, bytes=size, section=section,
                           native_address=address, writable=writable))
        if publish:
            add_view(f'{name}_{address:08x}', owner, scope=scope,
                     kind=kind or ('PAEA' if writable else 'QBEB'))
        return identifier

    modes = struct.unpack('<13I', read(mode_address, 52, writable=True))
    if modes != (1,) * 6 + (2,) * 3 + (1,) * 4:
        raise ValueError('The native track path modes changed.')
    add_data('track_path_options', 'm', mode_address, 52, width=4)

    names = struct.unpack('<13I', read(names_address, 52, writable=True))
    start = names_address - 0x74
    if names != tuple(start + offset for offset in (0, 8, 16, 24, 32, 40, 48, 56, 64, 72, 84, 96, 108)):
        raise ValueError('The native track path name pointers changed.')
    strings = add_data('track_path_basenames', 'b', start, names_address - start, publish=False)
    table = f'{module}_track_path_names'
    table_section = suffix + 'n'
    lines.extend((
        f'#pragma section("{table_section}", read, write)',
        f'extern "C" __declspec(allocate("{table_section}"))',
        f'const std::uint8_t* {table}[13] = {{',
    ))
    for index, address in enumerate(names):
        end = names[index + 1] if index + 1 < len(names) else names_address
        value, padding = read(address, end - address, writable=True).split(b'\0', 1)
        if not value or any(padding):
            raise ValueError(f'Invalid native track path name at {address:08X}.')
        offset = address - start
        lines.append(f'    {strings} + {offset},  // {value.decode("ascii")}')
        fixups.append(dict(owner='_' + table, offset=4 * index, target='_' + strings,
                           addend=offset, native_target=address))
    lines.append('};')
    owners.append(dict(name='_' + table, bytes=52, section=table_section,
                       native_address=names_address, writable=True))
    add_view(f'track_path_names_{names_address:08x}', '_' + table)

    add_data('track_path_directory', 'd', directory_address, 8)
    add_data('track_path_extension', 'e', extension_address, 4)
    add_data('track_path_smooth_time', 's', 0x74848c if server else 0x749424, 4, width=4)
    add_data('track_path_selected', 'i', 0x748490 if server else 0x749428, 4, width=4)
    add_data('track_path_none', 'o', 0x7485a4 if server else 0x74953c, 8)
    add_data('track_path_status_format', 'f', 0x7485ac if server else 0x749544, 37)
    if server:
        add_data('track_path_divisor', 'v', 0x6f30b0, 4, writable=False)
        add_data('track_child_update_speed_bias', 'x', 0x6eee48, 4, writable=False)
        add_data('track_pose_roll_scale', 'l', 0x6f41e4, 4, writable=False)
        add_data('track_pose_pitch_scale', 'p', 0x6f41e8, 4, writable=False)
        return

    add_data('crt_floor_control', 'c', 0x75cbb0, 4, width=4, scope='core@nr2003', kind='PAIA')

    rows, = struct.unpack('<I', read(0x749378, 4, writable=True))
    if rows != 0xb8f220:
        raise ValueError('The native Main path notification target changed.')
    zero_owner = '?main_zero_state_00761000@core@nr2003@@3PAEA'
    offset = rows - 0x761000
    lines.extend((
        f'extern "C" std::uint8_t track_zero_owner[] __asm__({json.dumps(zero_owner)});',
        '#pragma section(".mpt$r", read, write)',
        'extern "C" __declspec(allocate(".mpt$r"))',
        f'std::uint8_t* main_track_notification_rows = track_zero_owner + {offset};',
    ))
    owners.append(dict(name='_main_track_notification_rows', bytes=4, section='.mpt$r',
                       native_address=0x749378, writable=True))
    add_view('track_notify_rows_00749378', '_main_track_notification_rows', scope='core@nr2003')
    fixups.append(dict(owner='_main_track_notification_rows', offset=0, target=zero_owner,
                       addend=offset, native_target=rows))


def add_session_defaults(read, lines, owners, views, module):
    server = module == 'server'
    start = SESSION_DEFAULTS - (0x1000 if server else 0)
    section = '.sses$d' if server else '.mses$d'
    namespace = 'server' if server else 'core'
    identifier = f'{module}_session_defaults'
    owner = '_' + identifier
    words = struct.unpack(f'<{SESSION_DEFAULTS_SIZE // 4}I',
                          read(start, SESSION_DEFAULTS_SIZE, writable=True))
    lines.extend([
        f'#pragma section("{section}", read, write)',
        f'extern "C" __declspec(allocate("{section}")) __declspec(align(4))',
        f'std::uint32_t {identifier}[{len(words)}] = {{',
        *('    ' + ', '.join(f'0x{word:08x}' for word in words[pos:pos + 8]) + ','
          for pos in range(0, len(words), 8)),
        '};',
    ])
    owners.append(dict(name=owner, bytes=SESSION_DEFAULTS_SIZE, section=section,
                       native_address=start, writable=True))
    views.extend(dict(name=f'?{key}_{start + offset:08x}@{namespace}@nr2003@@3{kind}',
                      owner=owner, offset=offset, bytes=0)
                 for key, offset, kind in (('session_speed_thresholds', 0, 'RCHC'),
                                           ('session_system_defaults', 0x18, 'RCIC')))


def add_recording_prime(read, lines, owners, module):
    start = 0x71e908 if module == 'server' else RECORDING_PRIME_START
    prime = read(start, RECORDING_PRIME_END - RECORDING_PRIME_START, writable=True)
    identifier = f'{module}_recording_prime_{start:08x}'
    section = '.srec$p' if module == 'server' else '.mrec$p'
    lines.extend([
        f'#pragma section("{section}", read, write)',
        f'extern "C" __declspec(allocate("{section}")) __declspec(align(4))',
        f'std::uint8_t {identifier}[{len(prime)}] = {{',
        *('    ' + ', '.join(f'0x{byte:02x}' for byte in prime[pos:pos + 16]) + ','
          for pos in range(0, len(prime), 16)),
        '};',
    ])
    owners.append(dict(name='_' + identifier, bytes=len(prime), section=section,
                       native_address=start, writable=True))


def generate_main_windows(read, sections, raw, pe, optional_size):
    if struct.unpack('<I', read(TABLE, 4))[0] != DELETE:
        raise ValueError('The positive type-info deleting slot changed.')
    if struct.unpack('<5I', read(PIT_TABLE, 20)) != tuple(address for address, _ in PIT_CODE):
        raise ValueError('The five native pit table targets changed.')
    pit_section, = [i for i, (_, _, start, stored, _) in enumerate(sections)
                    if start <= PIT_TABLE - BASE and PIT_TABLE - BASE + 20 <= start + stored]
    pit_flags, = struct.unpack_from('<I', raw, pe + 24 + optional_size + pit_section * 40 + 36)
    if not pit_flags & 0x40000000 or pit_flags & 0x80000000:
        raise ValueError('The native pit table is not readonly.')
    if struct.unpack('<9I', read(CATEGORY_TABLE, 36)) != tuple(address for address, _ in CATEGORY_CODE):
        raise ValueError('The nine native category table targets changed.')
    category_section, = [i for i, (_, _, start, stored, _) in enumerate(sections)
                         if start <= CATEGORY_TABLE - BASE and CATEGORY_TABLE - BASE + 36 <= start + stored]
    category_flags, = struct.unpack_from('<I', raw, pe + 24 + optional_size + category_section * 40 + 36)
    if not category_flags & 0x40000000 or category_flags & 0x80000000:
        raise ValueError('The native category table is not readonly.')
    if read(RECORDING_DIRECTION, 1) != b'\x01':
        raise ValueError('The native recording direction byte changed.')
    for address in RECORDING_HISTORY_TICKS:
        if read(address, 4) != bytes.fromhex('ffffffff'):
            raise ValueError('A native recording history tick changed.')
        number, = [i for i, (_, _, start, stored, _) in enumerate(sections)
                   if start <= address - BASE and address - BASE + 4 <= start + stored]
        flags, = struct.unpack_from('<I', raw, pe + 24 + optional_size + number * 40 + 36)
        if not flags & 0x80000000:
            raise ValueError('A native recording history tick must be writable.')
    names = {}
    for address, size in NAME_BYTES.items():
        if struct.unpack('<II', read(address, 8)) != (TABLE, 0):
            raise ValueError('The encoded descriptor header changed.')
        name = read(address + 8, size)
        if not name.startswith(b'.?AV') or name[-1:] != b'\0' or b'\0' in name[:-1]:
            raise ValueError('The bounded descriptor name changed.')
        names[address] = name

    lines = [
        '// Generated private encoded windows, not original class or table extents.',
        '#include <cstddef>', '#include <cstdint>',
        '#if !defined(__clang__) || !defined(_M_IX86)',
        '#error Use Clang i386 for the observed code-symbol address label.', '#endif',
        'static_assert(sizeof(void*) == 4);',
        f'extern "C" const std::uint8_t type_info_delete_code[] __asm__({json.dumps(CODE_SYMBOL)});',
        'using NativeSlot = const std::uint8_t*;',
        '#pragma pack(push, 1)',
        'template <unsigned N> struct EncodedDescriptor {',
        '    const NativeSlot* table;', '    void* cached_name;',
        '    std::uint8_t encoded_name[N];', '};', '#pragma pack(pop)',
        '#pragma section(".mrtv", read)',
        'extern "C" __declspec(allocate(".mrtv")) __declspec(align(4))',
        'const NativeSlot main_type_info_table_006ffaf0[1] = {type_info_delete_code};',
    ]
    owners = [dict(name='_main_type_info_table_006ffaf0', bytes=4, section='.mrtv',
                   native_address=TABLE, writable=False)]
    fixups = [dict(owner=owners[0]['name'], offset=0, target=CODE_SYMBOL, addend=0,
                   native_target=DELETE)]
    for index, (address, name) in enumerate(names.items()):
        identifier = f'main_type_descriptor_{address:08x}'
        section = f'.mrti${index}'
        values = ', '.join(f'0x{value:02x}' for value in name)
        lines += [
            f'static_assert(sizeof(EncodedDescriptor<{len(name)}>) == {len(name) + 8});',
            f'static_assert(offsetof(EncodedDescriptor<{len(name)}>, cached_name) == 4);',
            f'static_assert(offsetof(EncodedDescriptor<{len(name)}>, encoded_name) == 8);',
            f'#pragma section("{section}", read, write)',
            'extern "C" __declspec(allocate("' + section + '")) __declspec(align(4))',
            f'EncodedDescriptor<{len(name)}> {identifier} = {{',
            '    main_type_info_table_006ffaf0, nullptr,', '    {' + values + '}', '};',
        ]
        owners.append(dict(name='_' + identifier, bytes=len(name) + 8, section=section,
                           native_address=address, writable=True))
        fixups.append(dict(owner='_' + identifier, offset=0, target=owners[0]['name'],
                           addend=0, native_target=TABLE))
    views = [dict(name=f'?{VIEWS[row["native_address"]]}@core@nr2003@@3PAEA',
                  owner=row['name'], offset=0, bytes=0) for row in owners]
    tables = [
        (PIT_TABLE, PIT_CODE, PIT_VIEW, 'main_pit_segment_table_006f5388', 'pit', '.mpit$v'),
        (CATEGORY_TABLE, CATEGORY_CODE, CATEGORY_VIEW, 'main_category_table_006f6d8c', 'category', '.mcat$v'),
    ]
    pure = (0x6c4ac0, '?pure_call_006c4ac0@menus@nr2003@@YAXXZ')
    flagger_tables = [
        (0x6f6d5c, (pure, pure)),
    ]
    for table, kind, base, update in (
        (0x6f6d48, 'start_finish', 0x599460, 0x598270),
        (0x6f6d64, 'stop_go', 0x5994a0, 0x598440),
        (0x6f6d78, 'pit', 0x5994e0, 0x598480),
    ):
        flagger_tables.append((table, (
            (base, f'?retain_{kind}_flagger_{base:08x}@physics@nr@@YIXPAX0@Z'),
            (base + 0x10, f'?release_{kind}_flagger_{base + 0x10:08x}@physics@nr@@YIEPAX0@Z'),
            (update, f'?update_{kind}_flagger_{update:08x}@physics@nr@@YIXPAX0I@Z'),
            (base + 0x20, f'?query_{kind}_flagger_{base + 0x20:08x}@physics@nr@@YIEPAX0I@Z'),
            (base + 0x30, f'?query_aux_{kind}_flagger_{base + 0x30:08x}@physics@nr@@YIEPAX0I@Z'),
        )))
    for index, (table, code) in enumerate(flagger_tables):
        if struct.unpack(f'<{len(code)}I', read(table, 4 * len(code), writable=False)) != tuple(a for a, _ in code):
            raise ValueError('A native flagger table changed.')
        tables.append((table, code, f'?track_section_view_{table:08x}@physics@nr@@3QBEB',
                       f'main_flagger_table_{table:08x}', f'flagger{index}', f'.mflv${index}'))
    for table, code, view, identifier, prefix, section in tables:
        owner = '_' + identifier
        for address, symbol in code:
            lines.append(f'extern "C" const std::uint8_t {prefix}_code_{address:08x}[] __asm__({json.dumps(symbol)});')
        lines += [
            f'#pragma section("{section}", read)',
            f'extern "C" __declspec(allocate("{section}")) __declspec(align(4))',
            f'const NativeSlot {identifier}[{len(code)}] = {{',
            '    ' + ', '.join(f'{prefix}_code_{address:08x}' for address, _ in code),
            '};',
        ]
        owners.append(dict(name=owner, bytes=len(code) * 4, section=section,
                           native_address=table, writable=False))
        fixups += [dict(owner=owner, offset=index * 4, target=symbol, addend=0,
                        native_target=address) for index, (address, symbol) in enumerate(code)]
        views.append(dict(name=view, owner=owner, offset=0, bytes=0))
    identifier = 'main_recording_copy_direction_0075012f'
    owner = '_' + identifier
    section = '.mrec$b'
    lines += [
        f'#pragma section("{section}", read, write)',
        f'extern "C" __declspec(allocate("{section}"))',
        f'std::uint8_t {identifier}[1] = {{0x01}};',
    ]
    owners.append(dict(name=owner, bytes=1, section=section,
                       native_address=RECORDING_DIRECTION, writable=True))
    views.append(dict(name=RECORDING_DIRECTION_VIEW, owner=owner, offset=0, bytes=0))
    # 00410C50 reads this block to seed the recorder. Keep its data local.
    add_recording_prime(read, lines, owners, 'main')
    format_bytes = read(LAYOUT_COLOR_FORMAT, 5)
    if format_bytes != b'0x%x\0':
        raise ValueError('The native layout color format changed.')
    identifier = 'main_layout_color_format_00755e44'
    owner = '_' + identifier
    section = '.mcol$f'
    lines += [
        f'#pragma section("{section}", read, write)',
        'extern "C" __declspec(allocate("' + section + '")) __declspec(align(4))',
        f'char {identifier}[{len(format_bytes)}] = {json.dumps(format_bytes[:-1].decode("ascii"))};',
        f'static_assert(sizeof({identifier}) == {len(format_bytes)});',
    ]
    owners.append(dict(name=owner, bytes=len(format_bytes), section=section,
                       native_address=LAYOUT_COLOR_FORMAT, writable=True))
    views.append(dict(name=LAYOUT_COLOR_FORMAT_VIEW, owner=owner, offset=0, bytes=0))

    background_start = 0x751380
    background_size = 52
    background_slices = struct.unpack('12s20s20s', read(background_start, background_size, writable=True))
    player_name = bytes.fromhex('706c61796572735c00002e002e73766700000000')
    if background_slices != (b'savegame\0\0\0\0', player_name, player_name):
        raise ValueError('The native background configuration names changed.')
    background_identifier = 'main_background_configuration_names_00751380'
    background_owner = '_' + background_identifier
    section = '.mbgc$n'
    lines += [
        f'#pragma section("{section}", read, write)',
        f'extern "C" __declspec(allocate("{section}")) __declspec(align(4))',
        f'std::uint8_t {background_identifier}[{background_size}] = {{',
        *('    ' + ', '.join(f'0x{byte:02x}' for byte in data) + ',' for data in background_slices),
        '};',
    ]
    owners.append(dict(name=background_owner, bytes=background_size, section=section,
                       native_address=background_start, writable=True))
    views.extend(dict(name=f'?background_configuration_view_{background_start + offset:08x}@core@nr2003@@3PAEA',
                      owner=background_owner, offset=offset, bytes=0)
                 for offset in (0x00, 0x0c, 0x16, 0x18, 0x1c, 0x20, 0x2a, 0x2c, 0x30))

    for index, address in enumerate(RECORDING_HISTORY_TICKS):
        identifier = f'main_recording_history_tick_{address:08x}'
        owner = '_' + identifier
        section = f'.mhst${index}'
        lines += [
            f'#pragma section("{section}", read, write)',
            'extern "C" __declspec(allocate("' + section + '")) __declspec(align(4))',
            f'std::uint8_t {identifier}[4] = {{0xff, 0xff, 0xff, 0xff}};',
        ]
        owners.append(dict(name=owner, bytes=4, section=section,
                           native_address=address, writable=True))
        views.append(dict(name=f'?recording_history_tick_{address:08x}@network@nr2003@@3PAEA',
                          owner=owner, offset=0, bytes=0))
    bank_targets = struct.unpack('<16I', read(MODEL_BANK_TABLE, 64))
    if bank_targets != (MODEL_BANK_DESCRIPTOR,) * 16:
        raise ValueError('The native model bank descriptor pointers changed.')
    bank_identifier = 'main_model_bank_descriptors_007216d8'
    bank_owner = '_' + bank_identifier
    lines += [
        f'extern "C" std::uint8_t model_bank_default_descriptor[] __asm__({json.dumps(MODEL_BANK_DESCRIPTOR_VIEW)});',
        '#pragma section(".mbnk$p", read, write)',
        'extern "C" __declspec(allocate(".mbnk$p")) __declspec(align(4))',
        f'std::uint8_t* {bank_identifier}[16] = {{',
        '    ' + ', '.join('model_bank_default_descriptor' for _ in bank_targets),
        '};',
    ]
    owners.append(dict(name=bank_owner, bytes=64, section='.mbnk$p',
                       native_address=MODEL_BANK_TABLE, writable=True))
    fixups += [dict(owner=bank_owner, offset=index * 4, target=MODEL_BANK_DESCRIPTOR_VIEW,
                    addend=0, native_target=address) for index, address in enumerate(bank_targets)]
    views.append(dict(name=MODEL_BANK_VIEW, owner=bank_owner, offset=0, bytes=0))
    class_values = struct.unpack('<5I', read(FOREGROUND_CLASS_TABLE, 20))
    if class_values != (1, 4, 4, 4, 4):
        raise ValueError('The native foreground class slot values changed.')
    class_identifier = 'main_foreground_class_slots_0072233c'
    class_owner = '_' + class_identifier
    lines += [
        '#pragma section(".mfcl$v", read, write)',
        'extern "C" __declspec(allocate(".mfcl$v")) __declspec(align(4))',
        f'std::uint32_t {class_identifier}[5] = {{' + ', '.join(map(str, class_values)) + '};',
    ]
    owners.append(dict(name=class_owner, bytes=20, section='.mfcl$v',
                       native_address=FOREGROUND_CLASS_TABLE, writable=True))
    views.append(dict(name=FOREGROUND_CLASS_VIEW, owner=class_owner, offset=0, bytes=0))

    add_session_defaults(read, lines, owners, views, module='main')

    # The intro and menu flags between these pairs have separate owners.
    for address, names, section in (
        (0x0072d58e, ('braking_help', 'traction_help'), '.mpcf$a'),
        (0x0072d593, ('racing_line', 'stability_control'), '.mpcf$b'),
    ):
        if read(address, 2, writable=True) != b'\x01\x01':
            raise ValueError('The native player control defaults changed.')
        identifier = f'main_player_control_{address:08x}'
        owner = '_' + identifier
        lines += [
            f'#pragma section("{section}", read, write)',
            f'extern "C" __declspec(allocate("{section}"))',
            f'std::uint8_t {identifier}[2] = {{1, 1}};',
        ]
        owners.append(dict(name=owner, bytes=2, section=section,
                           native_address=address, writable=True))
        views.extend(dict(name=f'?{name}_{address + offset:08x}@core@nr2003@@3EC',
                          owner=owner, offset=offset, bytes=0)
                     for offset, name in enumerate(names))

    track_words = struct.unpack('<9I', read(TRACK_MODEL_OUTPUTS, 36))
    track_owner = '_main_track_model_outputs'
    lines += [
        '#pragma section(".mtrk$w", read, write)',
        'extern "C" __declspec(allocate(".mtrk$w")) __declspec(align(4))',
        'std::uint32_t main_track_model_outputs[9] = {' +
        ', '.join(f'0x{word:08x}u' for word in track_words) + '};',
    ]
    owners.append(dict(name=track_owner, bytes=36, section='.mtrk$w',
                       native_address=TRACK_MODEL_OUTPUTS, writable=True))
    for offset in range(0, 36, 4):
        views.append(dict(name=f'?track_path_field_{TRACK_MODEL_OUTPUTS + offset:08x}@physics@nr@@3PAEA',
                          owner=track_owner, offset=offset, bytes=0))

    add_track_controller_data(read, lines, owners, fixups, views)

    # Main refresh writes this Float32 at 0054D628; refresh and force read it.
    address = 0x74c954
    if read(address, 4, writable=True) != b'\x00\x80\x93\x43':
        raise ValueError('The native model row threshold changed.')
    identifier = 'main_model_row_threshold_0074c954'
    owner = '_' + identifier
    section = '.mmrw$t'
    lines += [
        f'#pragma section("{section}", read, write)',
        f'extern "C" __declspec(allocate("{section}")) __declspec(align(4))',
        f'std::uint8_t {identifier}[4] = {{0x00, 0x80, 0x93, 0x43}};',
    ]
    owners.append(dict(name=owner, bytes=4, section=section,
                       native_address=address, writable=True))
    views.append(dict(name='?model_row_view_0074c954@core@nr2003@@3PAEA',
                      owner=owner, offset=0, bytes=0))

    for index, (address, name, scope, size) in enumerate(MAIN_X87_LITERALS):
        word = int.from_bytes(read(address, size, writable=False), 'little')
        identifier = f'main_x87_literal_{address:08x}'
        section = f'.mtfp${index}'
        alignment = min(size, address & -address)
        lines += [
            f'#pragma section("{section}", read)',
            f'extern "C" __declspec(allocate("{section}")) __declspec(align({alignment}))',
            f'const std::uint{size * 8}_t {identifier} = 0x{word:0{size * 2}x}u;',
        ]
        owner = '_' + identifier
        owners.append(dict(name=owner, bytes=size, section=section, native_address=address, writable=False))
        views.append(dict(name=f'?{name}@{scope}@@3QBEB', owner=owner, offset=0, bytes=0))
    return lines, owners, fixups, views


def add_track_controller_data(read, lines, owners, fixups, views):
    """Bind Main's controller outputs and the live spline pointer rows."""
    row_table = 0x74bb5c
    row_targets = (0xbd78bc, 0xbd78a0)
    if struct.unpack('<2I', read(row_table, 8, writable=True)) != row_targets:
        raise ValueError('The native track path row pointers changed.')
    row_symbols = [f'?track_path_field_{address:08x}@physics@nr@@3PAEA' for address in row_targets]
    for address, symbol in zip(row_targets, row_symbols):
        lines.append(f'extern "C" std::uint8_t path_{address:08x}[] __asm__({json.dumps(symbol)});')
    lines += [
        '#pragma section(".mtci$p", read, write)',
        'extern "C" __declspec(allocate(".mtci$p")) __declspec(align(4))',
        'std::uint8_t* main_track_initial_rows[2] = {' +
        ', '.join(f'path_{address:08x}' for address in row_targets) + '};',
    ]
    row_owner = '_main_track_initial_rows'
    owners.append(dict(name=row_owner, bytes=8, section='.mtci$p',
                       native_address=row_table, writable=True))
    views.append(dict(name='?track_initial_rows_0074bb5c@core@nr2003@@3PAEA',
                      owner=row_owner, offset=0, bytes=0))
    fixups.extend(dict(owner=row_owner, offset=index * 4, target=symbol, addend=0, native_target=address)
                  for index, (address, symbol) in enumerate(zip(row_targets, row_symbols)))

    first_output = 0x74bc0c
    outputs = struct.unpack('<2I', read(first_output, 8, writable=True))
    lines += [
        '#pragma section(".mtci$w", read, write)',
        'extern "C" __declspec(allocate(".mtci$w")) __declspec(align(4))',
        'std::uint32_t main_track_initial_outputs[2] = {' +
        ', '.join(f'0x{word:08x}u' for word in outputs) + '};',
    ]
    output_owner = '_main_track_initial_outputs'
    owners.append(dict(name=output_owner, bytes=8, section='.mtci$w',
                       native_address=first_output, writable=True))
    for index, slot in enumerate(('first', 'second')):
        offset = index * 4
        views.append(dict(name=f'?track_initial_{slot}_{first_output + offset:08x}@core@nr2003@@3PAEA',
                          owner=output_owner, offset=offset, bytes=0))


def add_main_track_runtime_data(read, lines, owners, fixups, views):
    target_address = 0x74851c
    targets = struct.unpack('<2I', read(target_address, 8, writable=True))
    lines.extend((
        '#pragma section(".mtrk$t", read, write)',
        'extern "C" __declspec(allocate(".mtrk$t"))',
        'std::uint32_t main_track_targets[2] = {' +
        ', '.join(f'0x{word:08x}u' for word in targets) + '};',
    ))
    owners.append(dict(name='_main_track_targets', bytes=8, section='.mtrk$t',
                       native_address=target_address, writable=True))
    for offset, slot in enumerate(('second', 'first')):
        address = target_address + 4 * offset
        views.append(dict(name=f'?track_target_{slot}_{address:08x}@core@nr2003@@3PAEA',
                          owner='_main_track_targets', offset=4 * offset, bytes=0))

    response_address = 0x74bf4c
    response_targets = (0xbdab90, 0xbdb0c0, 0xbdae18)
    if struct.unpack('<3I', read(response_address, 12, writable=True)) != response_targets:
        raise ValueError('The native Main track response targets changed.')
    zero_owner = '?main_zero_state_00761000@core@nr2003@@3PAEA'
    lines.extend((
        '#pragma section(".mtrk$r", read, write)',
        'extern "C" __declspec(allocate(".mtrk$r"))',
        'std::uint8_t* main_track_response[3] = {' +
        ', '.join(f'track_zero_owner + 0x{address - 0x761000:x}' for address in response_targets) + '};',
    ))
    owners.append(dict(name='_main_track_response', bytes=12, section='.mtrk$r',
                       native_address=response_address, writable=True))
    for index, (slot, target) in enumerate(zip(('samples', 'marks', 'limits'), response_targets)):
        address = response_address + 4 * index
        views.append(dict(name=f'?track_response_{slot}_{address:08x}@core@nr2003@@3PAEA',
                          owner='_main_track_response', offset=4 * index, bytes=0))
        fixups.append(dict(owner='_main_track_response', offset=4 * index, target=zero_owner,
                           addend=target - 0x761000, native_target=target))


def add_main_flagger_data(read, lines, owners, fixups, views):
    # Keep names and padding together; several views point inside a string.
    groups = (
        ('defaults', 0x721740, 0x72175c, (0x00, 0x04, 0x08)),
        ('profile_names', 0x721764, 0x72181e,
         (0x00, 0x0c, 0x1c, 0x20, 0x24, 0x28, 0x2c, 0x38, 0x44,
          0x54, 0x5c, 0x68, 0x74, 0x84, 0x8c, 0x98, 0xa4, 0xb4)),
        ('scene_names', 0x750c34, 0x750e56,
         (0x000, 0x014, 0x024, 0x034, 0x044, 0x054, 0x064, 0x070, 0x090, 0x0ac,
          0x0b4, 0x0d0, 0x0e8, 0x100, 0x118, 0x130, 0x13c, 0x144, 0x158, 0x16c,
          0x180, 0x194, 0x1a4, 0x1b4, 0x1c0, 0x1e0, 0x200, 0x208)),
    )
    for index, (name, start, end, offsets) in enumerate(groups):
        section = f'.mflg${index}'
        owner = 'main_flagger_' + name
        data = read(start, end - start, writable=True)
        lines.extend((
            f'#pragma section("{section}", read, write)',
            f'extern "C" __declspec(allocate("{section}")) __declspec(align(4))',
            f'std::uint8_t {owner}[{len(data)}] = {{',
            *('    ' + ', '.join(f'0x{byte:02x}' for byte in data[pos:pos + 16]) + ','
              for pos in range(0, len(data), 16)),
            '};',
        ))
        owners.append(dict(name='_' + owner, bytes=len(data), section=section,
                           native_address=start, writable=True))
        views.extend(dict(name=f'?track_section_view_{start+offset:08x}@physics@nr@@3PAEA',
                          owner='_' + owner, offset=offset, bytes=0) for offset in offsets)

    suffixes = 0x72175c
    targets = (0x72174c, 0x721754)
    if struct.unpack('<2I', read(suffixes, 8, writable=True)) != targets:
        raise ValueError('The native flagger filename keys changed.')
    table = '_main_flagger_file_keys'
    section = '.mflg$3'
    lines.extend((
        f'#pragma section("{section}", read, write)',
        f'extern "C" __declspec(allocate("{section}"))',
        'std::uint8_t* main_flagger_file_keys[2] = {main_flagger_defaults + 12, main_flagger_defaults + 20};',
    ))
    owners.append(dict(name=table, bytes=8, section=section, native_address=suffixes, writable=True))
    views.append(dict(name='?track_section_view_0072175c@physics@nr@@3PAEA',
                      owner=table, offset=0, bytes=0))
    fixups.extend(dict(owner=table, offset=4 * i, target='_main_flagger_defaults',
                       addend=address - 0x721740, native_target=address)
                  for i, address in enumerate(targets))


def add_main_time_locale_data(read, lines, owners, fixups):
    active_address, table_address = 0x75d0f8, 0x75d100
    table_size = 0xac
    targets = (
        # Abbreviated weekdays, then full weekdays (Sunday first).
        0x7590c8, 0x7590c4, 0x7590c0, 0x7590bc, 0x7590b8, 0x7590b4, 0x7590b0,
        0x6ffd38, 0x6ffd30, 0x6ffd28, 0x6ffd1c, 0x6ffd10, 0x6ffd08, 0x6ffcfc,
        # Abbreviated months, then full months (both May slots share 00758CF4).
        0x758d04, 0x758d00, 0x758cfc, 0x758cf8, 0x758cf4, 0x758cf0,
        0x758cec, 0x758ce8, 0x758ce4, 0x758ce0, 0x758cdc, 0x758cd8,
        0x6ffcf4, 0x6ffce8, 0x6ffce0, 0x6ffcd8, 0x758cf4, 0x6ffcd0,
        0x6ffcc8, 0x6ffcc0, 0x6ffcb4, 0x6ffcac, 0x6ffca0, 0x6ffc94,
        # AM, PM, short date, long date, time.
        0x6ffc90, 0x6ffc8c, 0x6ffc84, 0x6ffc70, 0x6ffc68,
    )
    if struct.unpack('<I', read(active_address, 4, writable=True)) != (table_address,):
        raise ValueError('The active Main CRT time locale does not point to the default table.')
    if struct.unpack('<43I', read(table_address, table_size, writable=True)) != targets:
        raise ValueError('The native Main CRT time locale table targets changed.')

    windows = {}
    for start, end, section, writable, alignment in (
        (0x6ffc68, 0x6ffd40, '.rdata$mtlc', False, 8),
        (0x758cd8, 0x758d08, '.mtlc$m', True, 8),
        (0x7590b0, 0x7590cc, '.mtlc$d', True, 16),
    ):
        data = read(start, end - start, writable=writable)
        identifier = f'main_time_locale_text_{start:08x}'
        windows[start] = (identifier, data)
        protection = 'read, write' if writable else 'read'
        kind = 'char' if writable else 'const char'
        values = [f'0x{byte:02x}' if byte < 0x80 else f'static_cast<char>(0x{byte:02x})'
                  for byte in data]
        lines.extend((
            f'#pragma section("{section}", {protection})',
            f'extern "C" __declspec(allocate("{section}")) __declspec(align({alignment}))',
            f'{kind} {identifier}[{len(data)}] = {{',
            *('    ' + ', '.join(values[pos:pos + 16]) + ',' for pos in range(0, len(values), 16)),
            '};',
        ))
        owners.append(dict(name='_' + identifier, bytes=len(data), section=section,
                           native_address=start, writable=writable))

    table = 'main_time_locale_default_0075d100'
    lines.extend((
        '#pragma section(".mtlc$t", read, write)',
        'extern "C" __declspec(allocate(".mtlc$t")) __declspec(align(4))',
        f'const char* {table}[43] = {{',
    ))
    for index, address in enumerate(targets):
        for start, (identifier, data) in windows.items():
            offset = address - start
            if 0 <= offset < len(data):
                if data[offset] == 0 or data.find(b'\0', offset) < 0:
                    raise ValueError(f'Invalid native Main CRT time locale text at {address:08X}.')
                lines.append(f'    {identifier} + {offset},')
                fixups.append(dict(owner='_' + table, offset=index * 4, target='_' + identifier,
                                   addend=offset, native_target=address))
                break
        else:
            raise ValueError(f'Native Main CRT time locale target {address:08X} is outside its windows.')
    lines.extend((
        '};',
        f'static_assert(sizeof({table}) == 0x{table_size:x});',
        '#pragma section(".mtlc$p", read, write)',
        'extern "C" __declspec(allocate(".mtlc$p")) __declspec(align(4))',
        f'const char* const* volatile lap_crt_data_0075d0f8 = {table};',
        'static_assert(sizeof(lap_crt_data_0075d0f8) == 4);',
    ))
    owners.append(dict(name='_' + table, bytes=table_size, section='.mtlc$t',
                       native_address=table_address, writable=True))
    owners.append(dict(name='_lap_crt_data_0075d0f8', bytes=4, section='.mtlc$p',
                       native_address=active_address, writable=True))
    fixups.append(dict(owner='_lap_crt_data_0075d0f8', offset=0, target='_' + table,
                       addend=0, native_target=table_address))


def add_car_windows(read, lines, owners, fixups, views, module):
    server = module == 'server'
    shift = 0x1000 if server else 0
    config_records = CAR_CONFIG_RECORDS - shift
    config_map = CAR_CONFIG_MAP - shift
    config_active = SERVER_CAR_CONFIG_ACTIVE if server else CAR_CONFIG_ACTIVE
    # The Server's live configuration is inside its loader-zero owner, not a copied row.
    active_owner = SERVER_ZERO_OWNER if server else CAR_CONFIG_ACTIVE_VIEW
    active_addend = config_active - SERVER_ZERO_START if server else 0
    template_records = CAR_TEMPLATE_RECORDS - shift
    template_map_address = CAR_TEMPLATE_MAP - shift
    template_directory = CAR_TEMPLATE_DIRECTORY - shift
    scope = 'server' if server else 'core'
    car_section = '.scar' if server else '.mcar'
    template_section = '.scrt' if server else '.mcrt'

    def add_car_records(address, count, stride, section, readonly):
        identifier = f'{module}_car_records_{address:08x}'
        size = stride * count
        words = struct.unpack(f'<{size // 4}I', read(address, size, writable=not readonly))
        protection = 'read' if readonly else 'read, write'
        qualifier = 'const ' if readonly else ''
        lines.extend((
            f'#pragma section("{section}", {protection})',
            f'extern "C" __declspec(allocate("{section}")) __declspec(align(4))',
            f'{qualifier}std::uint32_t {identifier}[{len(words)}] = {{',
        ))
        for index in range(0, len(words), 8):
            lines.append('    ' + ', '.join(f'0x{word:08x}u' for word in words[index:index + 8]) + ',')
        lines.append('};')
        owners.append(dict(name='_' + identifier, bytes=size, section=section,
                           native_address=address, writable=not readonly))
        return identifier

    config_stride = 0x1c8
    config_targets = struct.unpack('<30I', read(config_map, 120, writable=True))
    if set(config_targets) != {*range(config_records, config_map, config_stride), config_active}:
        raise ValueError('The native car configuration rows changed.')
    car_rows = add_car_records(config_records, 21, config_stride, car_section + '$d', False)
    map_name = f'{module}_car_configuration_map'
    active_type = 'std::uint8_t' if server else 'std::uint32_t'
    config_pointer_type = 'void*' if server else 'std::uint32_t*'
    lines.extend((
        f'extern "C" {active_type} active_car_configuration[] __asm__({json.dumps(active_owner)});',
        f'#pragma section("{car_section}$m", read, write)',
        f'extern "C" __declspec(allocate("{car_section}$m"))',
        f'{config_pointer_type} {map_name}[30] = {{',
    ))
    map_owner = '_' + map_name
    for index, address in enumerate(config_targets):
        active = address == config_active
        offset = active_addend if active else address - config_records
        target = active_owner if active else '_' + car_rows
        if active:
            expression = f'active_car_configuration + {offset}' if offset else 'active_car_configuration'
        else:
            expression = f'{car_rows} + {offset // 4}'
        lines.append(f'    {expression},')
        fixups.append(dict(owner=map_owner, offset=4 * index, target=target,
                           addend=offset, native_target=address))
    lines.append('};')
    owners.append(dict(name=map_owner, bytes=120, section=car_section + '$m',
                       native_address=config_map, writable=True))
    views.append(dict(name=f'?car_configuration_map_{config_map:08x}@{scope}@nr2003@@3PAIA',
                      owner=map_owner, offset=0, bytes=0))

    template_stride = 0x70
    template_targets = struct.unpack('<16I', read(template_map_address, 64, writable=False))
    if set(template_targets) != set(range(template_records, template_map_address, template_stride)):
        raise ValueError('The native car template rows changed.')
    templates = add_car_records(template_records, 16, template_stride, template_section + '$d', True)
    template_map_name = f'{module}_car_template_map'
    lines.extend((
        f'#pragma section("{template_section}$m", read)',
        f'extern "C" __declspec(allocate("{template_section}$m"))',
        f'const std::uint32_t* const {template_map_name}[16] = {{',
    ))
    template_map = '_' + template_map_name
    for index, address in enumerate(template_targets):
        offset = address - template_records
        lines.append(f'    {templates} + {offset // 4},')
        fixups.append(dict(owner=template_map, offset=4 * index, target='_' + templates,
                           addend=offset, native_target=address))
    lines.append('};')
    owners.append(dict(name=template_map, bytes=64, section=template_section + '$m',
                       native_address=template_map_address, writable=False))

    map_address, count, marker = struct.unpack('<3I', read(template_directory, 12, writable=True))
    if (map_address, count, marker) != (template_map_address, 16, 0xffff):
        raise ValueError('The native car template directory changed.')
    lines.extend((
        'struct CarTemplateDirectory { const std::uint32_t* const* records; std::uint32_t count, marker; };',
        f'#pragma section("{car_section}$t", read, write)',
        f'extern "C" __declspec(allocate("{car_section}$t"))',
        f'CarTemplateDirectory {module}_car_template_directory = {{{template_map_name}, {count}, 0x{marker:x}u}};',
    ))
    directory_owner = f'_{module}_car_template_directory'
    owners.append(dict(name=directory_owner, bytes=12, section=car_section + '$t',
                       native_address=template_directory, writable=True))
    fixups.append(dict(owner=directory_owner, offset=0, target=template_map,
                       addend=0, native_target=map_address))
    views.append(dict(name=f'?car_template_head_{template_directory:08x}@{scope}@nr2003@@3PAEA',
                      owner=directory_owner, offset=0, bytes=0))


def build_zero_tail(stock, output, compiler, views_path, module):
    if module == 'main':
        digest, virtual_size, rva = DIGEST, 0x895000, 0x31b000
        source = ROOT / 'src/runtime/main_image_data.cpp'
        owner = '?main_zero_state_00761000@core@nr2003@@3PAEA'
        early_start = 0x760b30
        early_owner = '?main_zero_prefix_00760b30@core@nr2003@@3PAEA'
    else:
        digest = SERVER_DIGEST
        virtual_size, rva = 0x894d19, 0x31a000
        source = ROOT / 'src/runtime/server_image_data.cpp'
        owner = SERVER_ZERO_OWNER
        early_start = 0x75fba0
        early_owner = '?server_zero_prefix_0075fba0@server@nr2003@@3PAEA'

    output = output.resolve()
    if output.is_relative_to((ROOT / 'src').resolve()):
        raise ValueError('Do not write zero-view build products under src.')
    start = BASE + rva + 0x46000
    size = ((virtual_size + 0xfff) & ~0xfff) - 0x46000
    early_size = start - early_start
    if stock is not None and stock.exists():
        original = stock.read_bytes()
        if hashlib.sha256(original).hexdigest() != digest:
            raise ValueError(f'The original {module} image does not match the recovered bytes.')
        pe, = struct.unpack_from('<I', original, 60)
        machine, count = struct.unpack_from('<HH', original, pe + 4)
        optional_size, = struct.unpack_from('<H', original, pe + 20)
        sections = [struct.unpack_from('<8sIIII12xI', original, pe + 24 + optional_size + 40 * i)
                    for i in range(count)]
        data, = [section for section in sections if section[0].rstrip(b'\0') == b'.data']
        if machine != 0x14c or (data[1], data[2], data[3], data[5]) != (
                virtual_size, rva, 0x46000, 0xc0000040):
            raise ValueError(f'The native {module} loader-zero span changed.')
        early_file_offset = data[4] + early_start - BASE - rva
        early_bytes = original[early_file_offset:early_file_offset + early_size]
        if len(early_bytes) != early_size or any(early_bytes):
            raise ValueError(f'The early {module} owner is not file-backed zero data.')
    source_digest = hashlib.sha256(source.read_bytes().replace(b'\r\n', b'\n')).hexdigest()
    manifest = json.loads(views_path.read_text(encoding='utf-8'))
    if (manifest['original_sha256'], manifest['zero_start'], manifest['zero_bytes'],
            manifest['owner_source_sha256']) != (digest, start, size, source_digest):
        raise ValueError(f'The {module} zero-view manifest does not match its owners.')
    views = []
    names = {owner, early_owner}
    requested = manifest['views']
    if module == 'main':
        requested.append(dict(name=SERVER_MODEL_INTERFACES_VIEW, native_address=SERVER_MODEL_INTERFACES))
    for view in requested:
        name, address = view['name'], view['native_address']
        if not name or name in names or type(address) is not int or not early_start <= address < start + size:
            raise ValueError(f'Invalid or duplicate {module} zero-data view.')
        names.add(name)
        view_owner, view_base = (early_owner, early_start) if address < start else (owner, start)
        views.append(dict(name=name, owner=view_owner, offset=address - view_base, bytes=0))
    output.parent.mkdir(parents=True, exist_ok=True)
    raw = output.with_suffix('.raw.obj')
    if compiler.name.lower() != 'cl.exe':
        raise ValueError(f'Use the MSVC x86 compiler for the {module} zero owner.')
    subprocess.run([str(compiler), '/nologo', '/c', '/std:c++17', '/W4', '/WX', '/Zl',
                    '/Fo' + str(raw), str(source)], check=True)
    recipe = output.with_suffix('.views.json')
    recipe.write_text(json.dumps(dict(source_sha256=hashlib.sha256(raw.read_bytes()).hexdigest(),
                                     owners=[dict(name=owner, bytes=size),
                                             dict(name=early_owner, bytes=early_size)], views=views), indent=2) + '\n',
                      encoding='utf-8')
    subprocess.run([sys.executable, str(ROOT / 'tools/publish-coff-views.py'),
                    str(raw), str(recipe), '--output', str(output)], check=True)
    raw.unlink()
    facts = dict(original_sha256=digest, source_sha256=source_digest, zero_start=start,
                 zero_bytes=size, owner_symbol=owner, views=views,
                 early_start=early_start, early_bytes=early_size, early_owner_symbol=early_owner,
                 manifest_sha256=hashlib.sha256(views_path.read_bytes()).hexdigest(),
                 scope='Native loader-zero tail and file-backed zero prefix, with typed base views only.')
    output.with_suffix('.layout.json').write_text(json.dumps(facts, indent=2) + '\n', encoding='utf-8')
    return facts


def build(stock, output, compiler, module='main'):
    output = output.resolve()
    output_root = ROOT / '.local' / f'{module}-build'
    if not output.is_relative_to(output_root.resolve()):
        raise ValueError(f'Keep {module.title()} data build products under {output_root}.')
    source = output.with_suffix('.cpp')
    facts = generate(stock, source, module)
    raw = output.with_suffix('.raw.obj')
    subprocess.run([str(compiler), '--target=i686-pc-windows-msvc', '-std=c++17',
                    '-fms-extensions', '-fno-exceptions', '-fno-rtti', '-fno-addrsig',
                    '-Werror=section', '-Werror=unknown-pragmas', '-O0',
                    '-c', str(source), '-o', str(raw)], check=True)
    recipe = output.with_suffix('.views.json')
    recipe.write_text(json.dumps(dict(source_sha256=hashlib.sha256(raw.read_bytes()).hexdigest(),
                                     owners=facts['owners'], views=facts['views']), indent=2) + '\n',
                      encoding='utf-8')
    subprocess.run([sys.executable, str(ROOT / 'tools/publish-coff-views.py'),
                    str(raw), str(recipe), '--output', str(output)], check=True)
    raw.unlink()
    return facts


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--stock', type=Path)
    parser.add_argument('--module', choices=('main', 'server'), default='main',
                        help='Select initialized data; use --zero-module for --zero-views.')
    parser.add_argument('--output', type=Path, required=True)
    parser.add_argument('--build', action='store_true')
    parser.add_argument('--compiler', type=Path)
    parser.add_argument('--zero-views', type=Path)
    parser.add_argument('--zero-module', choices=('main', 'server'), default='main')
    arguments = parser.parse_args()
    if arguments.zero_views and arguments.module != 'main':
        parser.error('--module server selects initialized data; use --zero-module server for --zero-views')
    if arguments.stock is None:
        filename = 'server.exe' if arguments.module == 'server' else 'NR2003.exe'
        arguments.stock = ROOT / 'NR_stock/Papyrus/NASCAR Racing 2003 Season' / filename
    if arguments.build:
        if arguments.compiler is None:
            parser.error('--build requires --compiler')
        if arguments.zero_views:
            result = build_zero_tail(arguments.stock, arguments.output,
                                     arguments.compiler, arguments.zero_views, arguments.zero_module)
            print(f'Generated {result["zero_bytes"]} loader-zero bytes and {len(result["views"])} strong views. No target code ran.')
        else:
            result = build(arguments.stock, arguments.output, arguments.compiler, arguments.module)
            print(f'Generated {result["readonly_bytes"] + result["writable_bytes"]} encoded bytes, '
                  f'{len(result["fixups"])} symbolic pointers and {len(result["views"])} address views. '
                  'No target code ran.')
    else:
        if arguments.zero_views:
            parser.error('--zero-views requires --build')
        result = generate(arguments.stock, arguments.output, arguments.module)
        print(f'Generated {result["readonly_bytes"] + result["writable_bytes"]} encoded bytes, '
              f'{len(result["fixups"])} symbolic pointers and {len(result["views"])} address views. '
              'No target code ran.')
