#include "game_server_track_child_rank.h"

namespace nr2003::core {
using nr::physics::track_half_006ea44c;

// NR2003.exe 00533560, 613 bytes.
void __thiscall SessionTrackFinishChild::rank_00533560(void* input) {
    auto* child = reinterpret_cast<std::uint8_t*>(this);
    auto* model = static_cast<std::uint8_t*>(input);

    float direction = 1.0f;
    const auto kind = server_packet_field<std::uint32_t>(child, 0x14);
    server_packet_field<float>(child, 0x38) = 1.0f;
    switch (kind) {
    case 6:
    case 8:
        direction = -1.0f;
        break;
    case 5:
    case 7:
        break;
    default:
        return;
    }

    using PairWrapFn = double (__cdecl*)(float, float);
    auto* const pair_wrap = reinterpret_cast<PairWrapFn>(&track_pair_wrap_00516d3a);
    using PathTableFn = std::uint8_t* (__thiscall*)(void*, void*);

    const float pos_bias = *reinterpret_cast<const float*>(track_rank_position_bias_006f52c0);
    const float lat_bias = *reinterpret_cast<const float*>(track_rank_lateral_bias_006f52bc);
    const float step_limit = *reinterpret_cast<const float*>(controller_step_constant_006ed000);
    const float forward_limit = *reinterpret_cast<const float*>(track_rank_forward_limit_006f52b8);

    std::uint8_t enabled[8]{};
    float upper[8]{};
    float lower[8]{};
    std::int32_t ranks[8]{};

    const auto base = reinterpret_cast<std::uintptr_t>(model) + 0x13DFu;
    for (std::uint32_t index = 0; index < 8; ++index) {
        auto* other = *reinterpret_cast<std::uint8_t* volatile*>(base + index * 0x5Du);
        if (other != nullptr) {
            auto* target_car = server_packet_field<std::uint8_t*>(child, 0x1C);
            const float cursor_width =
                (server_packet_field<float>(target_car, 0x1AC2) + server_packet_field<float>(other, 0x1AC2)) *
                track_half_006ea44c;
            const float target_pos = server_packet_field<float>(target_car, 0x186A);
            const float other_pos = server_packet_field<float>(other, 0x186A);

            lower[index] = static_cast<float>(pair_wrap(target_pos, other_pos - pos_bias) * static_cast<double>(cursor_width));
            upper[index] = static_cast<float>(pair_wrap(target_pos, other_pos + pos_bias) * static_cast<double>(cursor_width));
            ranks[index] = 1;

            auto* controller = server_packet_field<std::uint8_t*>(model, 0x13B3);
            auto* vtable = server_packet_field<std::uint8_t*>(controller, 0);
            auto* tables = server_packet_field<PathTableFn>(vtable, 0x4C)(controller, model);

            const auto row = server_packet_field<std::uint32_t>(other, 0x186E);
            const std::uint32_t row_offset = row * 28u;
            const float other_lat = server_packet_field<float>(other, 0x1886);
            auto* table_lo = server_packet_field<std::uint8_t*>(tables, 0x10);
            auto* table_hi = server_packet_field<std::uint8_t*>(tables, 0x14);
            const float bound_lo = server_packet_field<float>(table_lo, row_offset + 0x14);
            const float bound_hi = server_packet_field<float>(table_hi, row_offset + 0x14);

            std::uint8_t is_enabled = 0;
            if (static_cast<double>(bound_lo) > static_cast<double>(other_lat) - static_cast<double>(lat_bias) &&
                static_cast<double>(bound_hi) < static_cast<double>(other_lat) + static_cast<double>(lat_bias)) {
                is_enabled = 1;
            }
            enabled[index] = is_enabled;
        }
    }

    auto* target = server_packet_field<std::uint8_t*>(child, 0x1C);
    bool changed;
    do {
        changed = false;
        for (std::uint32_t index = 0; index < 8; ++index) {
            auto* candidate = *reinterpret_cast<std::uint8_t* volatile*>(base + index * 0x5Du);
            if (candidate != target) {
                if (candidate == nullptr) continue;
                if (!(lower[index] < step_limit)) continue;
                if (!(upper[index] > forward_limit)) continue;
                const double target_dir = static_cast<double>(direction) * static_cast<double>(server_packet_field<float>(target, 0x1886));
                const double cand_dir = static_cast<double>(direction) * static_cast<double>(server_packet_field<float>(candidate, 0x1886));
                if (!(target_dir < cand_dir)) continue;
            }
            for (std::uint32_t inner = 0; inner < 8; ++inner) {
                auto* other = *reinterpret_cast<std::uint8_t* volatile*>(base + inner * 0x5Du);
                if (other == nullptr || candidate == other || enabled[inner] == 0) continue;
                const double cand_dir = static_cast<double>(direction) * static_cast<double>(server_packet_field<float>(candidate, 0x1886));
                const double other_dir = static_cast<double>(direction) * static_cast<double>(server_packet_field<float>(other, 0x1886));
                if (!(cand_dir < other_dir)) continue;
                if (!(lower[inner] < upper[index])) continue;
                if (!(upper[inner] > lower[index])) continue;
                const std::int32_t previous = ranks[inner];
                if (ranks[index] <= previous) {
                    const std::int32_t next_rank = previous + 1;
                    changed = true;
                    ranks[index] = next_rank;
                    if (candidate == target)
                        server_packet_field<float>(child, 0x38) = static_cast<float>(next_rank);
                }
            }
        }
    } while (changed);
}
}
