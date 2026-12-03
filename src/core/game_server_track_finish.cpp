#include "game_server_track_updates.h"
#include "game_server_track_step.h"
#include "../menus/audio_buffer_layout.h"
#include <cmath>

namespace nr2003::core {
using nr::physics::track_zero_006ea454;
using menus::audio_fade_step_006ea4cc;

// Native views do not establish complete constant or child-object extents.
extern const std::uint8_t track_finish_span_006f51cc[];
extern const std::uint8_t track_finish_scale_006f51c8[];
extern const std::uint8_t track_finish_floor_006ed020[];
extern const std::uint8_t track_finish_limit_006ef678[];

// NR2003.exe 0052B520, 1038 bytes.
void __thiscall SessionTrackModel::finish_0052b520() {
    auto* model = reinterpret_cast<std::uint8_t*>(this);
    if (server_packet_field<std::uint32_t>(model, 4) == 0) return;

    const auto first = server_packet_field<std::uint32_t>(model, 0x1B71);
    const auto second = server_packet_field<std::uint32_t>(model, 0x1B85);
    server_packet_field<std::uint32_t>(model, 0x1B79) = first;
    const auto third = server_packet_field<std::uint32_t>(model, 0x1B89);
    server_packet_field<std::uint32_t>(model, 0x1B75) = first;
    server_packet_field<std::uint32_t>(model, 0x1BAD) = second;
    server_packet_field<std::uint32_t>(model, 0x1BB1) = third;

    for (std::uint32_t offset = 0x13C3, count = 8; count != 0; --count, offset += 0x5D)
        reinterpret_cast<SessionTrackFinishChild*>(model + offset)->finish_00530110(model);

    using CapacityFn = double (__thiscall*)(void*, void*, std::uint32_t);
    using RatesFn = void (__thiscall*)(void*, void*, std::uint32_t, float*, float*);
    using PathTableFn = std::uint8_t* (__thiscall*)(void*, void*);

    const float sum_abs = std::fabs(server_packet_field<float>(model, 0x1B85) + server_packet_field<float>(model, 0x1B89));
    const float fade_step = *reinterpret_cast<const float*>(&audio_fade_step_006ea4cc);
    if (sum_abs < fade_step) {
        const float min_1bad = server_packet_field<float>(model, 0x1B95);
        const float cur_1bad = server_packet_field<float>(model, 0x1BAD);
        server_packet_field<float>(model, 0x1BAD) = (cur_1bad > min_1bad) ? cur_1bad : min_1bad;

        const float min_1bb1 = server_packet_field<float>(model, 0x1B99);
        const float cur_1bb1 = server_packet_field<float>(model, 0x1BB1);
        server_packet_field<float>(model, 0x1BB1) = (cur_1bb1 > min_1bb1) ? cur_1bb1 : min_1bb1;
    }

    float sum = server_packet_field<float>(model, 0x1BB1) + server_packet_field<float>(model, 0x1BAD);
    auto* controller = server_packet_field<std::uint8_t*>(model, 0x13B3);
    auto* vt = server_packet_field<std::uint8_t*>(controller, 0);
    const float capacity = static_cast<float>(
        server_packet_field<CapacityFn>(vt, 0x40)(controller, model, server_packet_field<std::uint32_t>(model, 0x186E)));
    if (sum > capacity) {
        const double ratio = static_cast<double>(capacity) / static_cast<double>(sum);
        server_packet_field<float>(model, 0x1BAD) = static_cast<float>(ratio * static_cast<double>(server_packet_field<float>(model, 0x1BAD)));
        server_packet_field<float>(model, 0x1BB1) = static_cast<float>(ratio * static_cast<double>(server_packet_field<float>(model, 0x1BB1)));
    }

    float first_rate = 0.0f;
    float second_rate = 0.0f;
    controller = server_packet_field<std::uint8_t*>(model, 0x13B3);
    vt = server_packet_field<std::uint8_t*>(controller, 0);
    server_packet_field<RatesFn>(vt, 0x48)(controller, model, server_packet_field<std::uint32_t>(model, 0x186E), &first_rate, &second_rate);

    sum = static_cast<float>(
        static_cast<double>(first_rate) * static_cast<double>(server_packet_field<float>(model, 0x1BB1)) +
        static_cast<double>(second_rate) * static_cast<double>(server_packet_field<float>(model, 0x1BAD)));

    controller = server_packet_field<std::uint8_t*>(model, 0x13B3);
    vt = server_packet_field<std::uint8_t*>(controller, 0);
    auto* tables = server_packet_field<PathTableFn>(vt, 0x4C)(controller, model);
    const std::uint32_t row = server_packet_field<std::uint32_t>(model, 0x186E);
    auto* center_rows = server_packet_field<std::uint8_t*>(tables, 0x0C);
    const float rel_lat = server_packet_field<float>(model, 0x1886) - server_packet_field<float>(center_rows, row * 28u + 0x14u);

    float target = sum;
    if (sum > server_packet_field<float>(model, 0x1BA1)) {
        target = server_packet_field<float>(model, 0x1BA1);
    } else if (sum < server_packet_field<float>(model, 0x1BA5)) {
        target = server_packet_field<float>(model, 0x1BA5);
    }

    if (!(target == sum)) {
        if (sum > target) {
            const float val_1bb1 = server_packet_field<float>(model, 0x1BB1);
            const double next_1bad =
                (static_cast<double>(target) - static_cast<double>(first_rate) * static_cast<double>(val_1bb1)) /
                static_cast<double>(second_rate);
            server_packet_field<float>(model, 0x1BAD) = static_cast<float>(next_1bad);
            if (next_1bad + static_cast<double>(val_1bb1) > static_cast<double>(capacity)) {
                const double cap_rem = static_cast<double>(capacity) - static_cast<double>(val_1bb1);
                server_packet_field<float>(model, 0x1BAD) = static_cast<float>(cap_rem);
                if (static_cast<double>(second_rate) * static_cast<double>(capacity) < static_cast<double>(target)) {
                    const double delta =
                        static_cast<double>(second_rate) * cap_rem +
                        static_cast<double>(first_rate) * static_cast<double>(val_1bb1) -
                        static_cast<double>(target);
                    const float new_1bad = static_cast<float>(cap_rem + delta);
                    server_packet_field<float>(model, 0x1BAD) = new_1bad;
                    const double new_1bb1_ext = static_cast<double>(val_1bb1) - delta;
                    server_packet_field<float>(model, 0x1BB1) = static_cast<float>(new_1bb1_ext);
                    if (new_1bad < track_zero_006ea454)
                        server_packet_field<float>(model, 0x1BAD) = 0.0f;
                    if (new_1bb1_ext < static_cast<double>(track_zero_006ea454))
                        server_packet_field<float>(model, 0x1BB1) = 0.0f;
                }
            }
        } else {
            const float val_1bad = server_packet_field<float>(model, 0x1BAD);
            const double next_1bb1 =
                (static_cast<double>(target) - static_cast<double>(second_rate) * static_cast<double>(val_1bad)) /
                static_cast<double>(first_rate);
            server_packet_field<float>(model, 0x1BB1) = static_cast<float>(next_1bb1);
            if (next_1bb1 + static_cast<double>(val_1bad) > static_cast<double>(capacity)) {
                const double cap_rem = static_cast<double>(capacity) - static_cast<double>(val_1bad);
                server_packet_field<float>(model, 0x1BB1) = static_cast<float>(cap_rem);
                if (static_cast<double>(first_rate) * static_cast<double>(capacity) > static_cast<double>(target)) {
                    const double delta =
                        cap_rem * static_cast<double>(first_rate) +
                        static_cast<double>(second_rate) * static_cast<double>(val_1bad) -
                        static_cast<double>(target);
                    const float new_1bad = static_cast<float>(delta + static_cast<double>(val_1bad));
                    server_packet_field<float>(model, 0x1BAD) = new_1bad;
                    const float new_1bb1 = static_cast<float>(
                        static_cast<double>(server_packet_field<float>(model, 0x1BB1)) - delta);
                    server_packet_field<float>(model, 0x1BB1) = new_1bb1;
                    if (new_1bad < track_zero_006ea454)
                        server_packet_field<float>(model, 0x1BAD) = 0.0f;
                    if (new_1bb1 < track_zero_006ea454)
                        server_packet_field<float>(model, 0x1BB1) = 0.0f;
                }
            }
        }
    }

    const double span = static_cast<double>(server_packet_field<float>(model, 0x1BA1)) -
                        static_cast<double>(server_packet_field<float>(model, 0x1BA5));
    server_packet_field<float>(model, 0x1BA9) = 1.0f;
    const float finish_span = *reinterpret_cast<const float*>(track_finish_span_006f51cc);
    const float finish_scale = *reinterpret_cast<const float*>(track_finish_scale_006f51c8);
    const float step_const = *reinterpret_cast<const float*>(controller_step_constant_006efb28);
    if (span < static_cast<double>(finish_span)) {
        server_packet_field<float>(model, 0x1BA9) =
            static_cast<float>(span * static_cast<double>(finish_scale) + static_cast<double>(step_const));
    }

    const double upper_gap = static_cast<double>(server_packet_field<float>(model, 0x1BA1)) - static_cast<double>(rel_lat);
    const float lower_gap = static_cast<float>(
        static_cast<double>(rel_lat) - static_cast<double>(server_packet_field<float>(model, 0x1BA5)));
    double margin = (upper_gap > static_cast<double>(lower_gap)) ? static_cast<double>(lower_gap) : upper_gap;
    if (margin < static_cast<double>(track_zero_006ea454)) {
        margin = static_cast<double>(track_zero_006ea454);
    } else {
        const float finish_limit = *reinterpret_cast<const float*>(track_finish_limit_006ef678);
        if (!(margin < static_cast<double>(finish_limit)))
            return;
    }

    const float finish_floor = *reinterpret_cast<const float*>(track_finish_floor_006ed020);
    server_packet_field<float>(model, 0x1BA9) =
        static_cast<float>((margin * static_cast<double>(finish_scale) + static_cast<double>(finish_floor)) *
                           static_cast<double>(server_packet_field<float>(model, 0x1BA9)));
}
}
