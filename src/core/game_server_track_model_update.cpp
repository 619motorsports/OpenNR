#include "game_server_track_model_update.h"

namespace nr2003::core {
using nr::physics::track_zero_006ea454;
using nr::physics::track_half_006ea44c;

// NR2003.exe 0052B930, 1278 bytes. The four scratch words retain their native aliases.
void __thiscall SessionTrackModel::update_0052b930() {
    auto* volatile captured = reinterpret_cast<std::uint8_t*>(this);
    struct Scratch { std::uint32_t capacity, value, second, first; };
    volatile Scratch scratch;
    std::uint16_t status;
    using Switch = void (__thiscall*)(void*, void*);
    auto* receiver = server_packet_field<std::uint8_t*>(captured, 0x13B3);
    if (server_packet_field<void*>(captured, 0x13B7) != receiver) {
        auto* table = server_packet_field<std::uint8_t*>(receiver, 0);
        server_packet_field<Switch>(table, 4)(receiver, captured);
        receiver = server_packet_field<std::uint8_t*>(captured, 0x13B7);
        server_packet_field<void*>(captured, 0x13B3) = receiver;
        if (server_packet_field<std::uint32_t>(receiver, 8) != 8)
            server_packet_field<void*>(captured, 0x1B91) = receiver;
        table = server_packet_field<std::uint8_t*>(receiver, 0);
        server_packet_field<Switch>(table, 0)(receiver, captured);
    }
    if (server_packet_field<std::uint32_t>(captured, 4) == 0 || nr::physics::race_mode_005099b0() == 5) goto clear_flag;
    {
        const auto index = server_packet_field<std::uint32_t>(captured, 0x5B2);
        server_packet_field<std::uint8_t>(captured, 0x16B7) = 1;
        const auto mark = (server_simulation_tick_00546840() << 8) + index;
        auto cursor = reinterpret_cast<std::uintptr_t>(captured) + 0x13DFu;
        for (std::uint32_t remaining = 8; remaining != 0; --remaining, cursor += 0x5Du) {
            if (*reinterpret_cast<volatile std::uint32_t*>(cursor - 12u) != 0) {
                auto* other = *reinterpret_cast<std::uint8_t* volatile*>(cursor);
                server_packet_field<std::uint32_t>(other, 0x16AB) = mark;
            }
        }
        using Notify = void (__thiscall*)(void*, void*, void*);
        auto* link = server_packet_field<std::uint8_t*>(captured, 4);
        auto* current = link ? reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(link) - 4u) : nullptr;
        scratch.capacity = 0;
        if (current != captured) {
            do {
                if (track_pair_speed_far_0052a3a0(current, captured) || static_cast<std::int32_t>(scratch.capacity) >= 6) break;
                if (reinterpret_cast<SessionTrackModel*>(captured)->accept_neighbor_0052bee0(current)) {
                    if (server_packet_field<std::uint32_t>(current, 0x16AB) != mark) {
                        server_packet_field<std::uint32_t>(current, 0x16AB) = mark;
                        receiver = server_packet_field<std::uint8_t*>(captured, 0x13A7);
                        auto* table = server_packet_field<std::uint8_t*>(receiver, 0);
                        server_packet_field<Notify>(table, 0x1C)(receiver, captured, current);
                    }
                    scratch.capacity = scratch.capacity + 1u;
                }
                link = server_packet_field<std::uint8_t*>(current, 4);
                current = link ? reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(link) - 4u) : nullptr;
            } while (current != captured);
            if (static_cast<std::int32_t>(scratch.capacity) < 2 && current != captured &&
                !track_pair_far_0052a360(current, captured) &&
                reinterpret_cast<SessionTrackModel*>(captured)->accept_neighbor_0052bee0(current) &&
                server_packet_field<std::uint32_t>(current, 0x16AB) != mark) {
                server_packet_field<std::uint32_t>(current, 0x16AB) = mark;
                receiver = server_packet_field<std::uint8_t*>(captured, 0x13A7);
                auto* table = server_packet_field<std::uint8_t*>(receiver, 0);
                server_packet_field<Notify>(table, 0x1C)(receiver, captured, current);
            }
        }
        link = server_packet_field<std::uint8_t*>(captured, 8);
        current = link ? reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(link) - 4u) : nullptr;
        scratch.capacity = 0;
        while (current != captured) {
            if (track_pair_speed_far_0052a3a0(captured, current) || static_cast<std::int32_t>(scratch.capacity) >= 4) break;
            if (reinterpret_cast<SessionTrackModel*>(captured)->accept_neighbor_0052bee0(current)) {
                if (server_packet_field<std::uint32_t>(current, 0x16AB) != mark) {
                    server_packet_field<std::uint32_t>(current, 0x16AB) = mark;
                    receiver = server_packet_field<std::uint8_t*>(captured, 0x13A7);
                    auto* table = server_packet_field<std::uint8_t*>(receiver, 0);
                    server_packet_field<Notify>(table, 0x20)(receiver, captured, current);
                }
                scratch.capacity = scratch.capacity + 1u;
            }
            link = server_packet_field<std::uint8_t*>(current, 8);
            current = link ? reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(link) - 4u) : nullptr;
        }
    }
    notify_neighbors_0052b420();
    clear_track_response_00533820(captured);
    prepare_track_response_00533830(captured);

    using CapacityFn = double (__thiscall*)(void*, void*, std::uint32_t);
    using RatesFn = void (__thiscall*)(void*, void*, std::uint32_t, float*, float*);
    using PathTableFn = std::uint8_t* (__thiscall*)(void*, void*);
    using EvalFn = double (__thiscall*)(void*, void*, std::uint32_t, float, float);
    using FloatGetterFn = double (__cdecl*)();

    {
        receiver = server_packet_field<std::uint8_t*>(captured, 0x13B3);
        auto* recv_vt = server_packet_field<std::uint8_t*>(receiver, 0);
        const double cap_ext = server_packet_field<CapacityFn>(recv_vt, 0x40)(
            receiver, captured, server_packet_field<std::uint32_t>(captured, 0x186E));
        const float capacity = static_cast<float>(cap_ext);
        server_packet_field<float>(captured, 0x1BB5) = static_cast<float>(-cap_ext);
        server_packet_field<std::uint32_t>(captured, 0x1BB9) = 0;
        server_packet_field<std::uint32_t>(captured, 0x1BBD) = 0;
        server_packet_field<float>(captured, 0x1BC1) = capacity;
        server_packet_field<float>(captured, 0x1BC5) = capacity;
        server_packet_field<float>(captured, 0x1BC9) = capacity;
        server_packet_field<std::uint8_t>(captured, 0x1BCD) &= 0xFCu;

        auto child = reinterpret_cast<std::uintptr_t>(captured) + 0x13C3u;
        for (std::uint32_t remaining = 8; remaining != 0; --remaining, child += 0x5Du) {
            reinterpret_cast<SessionTrackFinishChild*>(child)->update_00530ca0(captured);
        }
        const auto flags_byte = server_packet_field<std::uint8_t>(captured, 0x1BCD);
        apply_track_response_00534050(
            captured,
            server_packet_field<std::uint32_t>(captured, 0x1BB5),
            server_packet_field<std::uint32_t>(captured, 0x1BC1),
            static_cast<std::uint32_t>(flags_byte & 1u),
            static_cast<std::uint32_t>((flags_byte >> 1) & 1u));

        const float response_value = static_cast<float>(
            reinterpret_cast<FloatGetterFn>(&track_response_value_00534650)());
        track_response_pair_00534660(captured + 0x1BA1, captured + 0x1BA5);

        float first_rate = 0.0f;
        float second_rate = 0.0f;
        receiver = server_packet_field<std::uint8_t*>(captured, 0x13B3);
        recv_vt = server_packet_field<std::uint8_t*>(receiver, 0);
        server_packet_field<RatesFn>(recv_vt, 0x48)(
            receiver, captured, server_packet_field<std::uint32_t>(captured, 0x186E), &first_rate, &second_rate);

        if (response_value < track_zero_006ea454) {
            server_packet_field<float>(captured, 0x1B95) =
                static_cast<float>(static_cast<double>(response_value) / static_cast<double>(second_rate));
            const double val_1b99 = static_cast<double>(second_rate) * static_cast<double>(capacity) +
                                    static_cast<double>(server_packet_field<float>(captured, 0x1BBD));
            server_packet_field<float>(captured, 0x1B99) =
                (val_1b99 < static_cast<double>(track_zero_006ea454)) ? 0.0f : static_cast<float>(val_1b99);
        } else {
            const double val_1b95 = static_cast<double>(server_packet_field<float>(captured, 0x1BB9)) -
                                    static_cast<double>(first_rate) * static_cast<double>(capacity);
            server_packet_field<float>(captured, 0x1B95) =
                (val_1b95 < static_cast<double>(track_zero_006ea454)) ? 0.0f : static_cast<float>(val_1b95);
            server_packet_field<float>(captured, 0x1B99) =
                static_cast<float>(static_cast<double>(response_value) / static_cast<double>(first_rate));
        }

        if (server_packet_field<float>(captured, 0x1B95) > capacity)
            server_packet_field<float>(captured, 0x1B95) = capacity;
        if (server_packet_field<float>(captured, 0x1B99) > capacity)
            server_packet_field<float>(captured, 0x1B99) = capacity;
    }

    server_packet_field<float>(captured, 0x1B9D) = static_cast<float>(
        reinterpret_cast<FloatGetterFn>(&track_response_limit_00534640)());

    server_packet_field<std::uint32_t>(captured, 0x16AF) = 0;
    server_packet_field<std::uint32_t>(captured, 0x16B3) = 0;
    {
        auto child = reinterpret_cast<std::uintptr_t>(captured) + 0x13C3u;
        for (std::uint32_t remaining = 8; remaining != 0; --remaining, child += 0x5Du) {
            reinterpret_cast<SessionTrackFinishChild*>(child)->dispatch_00533540(captured);
            switch (*reinterpret_cast<volatile std::uint32_t*>(child + 0x10u)) {
            case 0: continue;
            case 6: server_packet_field<std::uint32_t>(captured, 0x16B3) += 2;
            case 3: case 4: case 5: case 7: server_packet_field<std::uint32_t>(captured, 0x16B3) += 1;
            default: server_packet_field<std::uint32_t>(captured, 0x16AF) += 1;
            }
        }
        const auto count = server_packet_field<std::uint32_t>(captured, 0x16AF);
        const std::int32_t scaled_count = static_cast<std::int32_t>(count * count) / 64;
        server_packet_field<float>(captured, 0x1BEE) = static_cast<float>(
            static_cast<double>(scaled_count) * static_cast<double>(track_half_006ea44c) +
            static_cast<double>(server_packet_field<float>(captured, 0x1BEA)));

        child = reinterpret_cast<std::uintptr_t>(captured) + 0x13C3u;
        for (std::uint32_t remaining = 8; remaining != 0; --remaining, child += 0x5Du)
            reinterpret_cast<SessionTrackFinishChild*>(child)->rank_00533560(captured);
        if (server_packet_field<std::uint8_t>(captured, 0x16B7) == 0) {
            auto cursor = reinterpret_cast<std::uintptr_t>(captured) + 0x13DFu;
            for (std::uint32_t index = 0; index < 8; ++index, cursor += 0x5Du) {
                if (*reinterpret_cast<volatile std::uint32_t*>(cursor - 12u) != 6) continue;
                auto* other = *reinterpret_cast<std::uint8_t* volatile*>(cursor);
                if ((server_packet_field<std::uint32_t>(other, 0x139F) & 0x200u) != 0 &&
                    (server_packet_field<std::uint32_t>(captured, 0x139F) & 0x200u) == 0) continue;
                if (track_pair_notify_0052abc0(captured, other)) {
                    server_packet_field<std::uint8_t>(captured, 0x16B7) = 1;
                    break;
                }
            }
        }
    }
    {
        const auto flags = server_packet_field<std::uint8_t>(captured, 0x16B7);
        server_packet_field<std::uint8_t>(captured, 0x16B8) = 0;
        if (flags != 0) goto clear_flag;
    }
    {
        auto* path_ctrl = server_packet_field<std::uint8_t*>(captured, 0x1B91);
        auto* path_vt = server_packet_field<std::uint8_t*>(path_ctrl, 0);
        const std::uint32_t row = server_packet_field<std::uint32_t>(captured, 0x186E);
        auto* tables = server_packet_field<PathTableFn>(path_vt, 0x4C)(path_ctrl, captured);
        auto* table_lo = server_packet_field<std::uint8_t*>(tables, 0x10);
        auto* table_hi = server_packet_field<std::uint8_t*>(tables, 0x14);
        const std::uint32_t row_offset = row * 28u;
        const float bound_lo = server_packet_field<float>(table_lo, row_offset + 0x14u);
        const float bound_hi = server_packet_field<float>(table_hi, row_offset + 0x14u);
        const float cur_lat = server_packet_field<float>(captured, 0x1886);
        if (!(cur_lat < bound_lo) || !(cur_lat > bound_hi)) goto clear_flag;

        receiver = server_packet_field<std::uint8_t*>(captured, 0x13B3);
        auto* recv_vt = server_packet_field<std::uint8_t*>(receiver, 0);
        const double eval_lat = server_packet_field<EvalFn>(recv_vt, 0x18)(
            receiver, captured, server_packet_field<std::uint32_t>(captured, 0x186E),
            server_packet_field<float>(captured, 0x1B95),
            server_packet_field<float>(captured, 0x1B99));
        if (!(eval_lat < static_cast<double>(bound_lo))) goto clear_flag;
        server_packet_field<std::uint8_t>(captured, 0x16B9) = 0;
        if (eval_lat > static_cast<double>(bound_hi))
            server_packet_field<std::uint8_t>(captured, 0x16B8) = 1;
        return;
    }
clear_flag:
    server_packet_field<std::uint8_t>(captured, 0x16B9) = 0;
}
}
