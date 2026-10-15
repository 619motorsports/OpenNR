#include "game_server_track_updates.h"

namespace nr2003::core {
// NR2003.exe 0050F4F0, one byte; 0050F500, 52 bytes.
void __cdecl session_track_noop_0050f4f0() {}
void __thiscall SessionTrackTimer::dispatch_0050f500() {
    auto* timer = reinterpret_cast<std::uint8_t*>(this);
    const auto tick = *reinterpret_cast<volatile std::uint32_t*>(track_timer_tick_00b93298);
    if (tick % server_packet_field<std::uint32_t>(timer, 0) != 0) return;
    using Callback = void (__cdecl*)(void*);
    const auto callback = server_packet_field<Callback>(timer, 4);
    if (callback != nullptr) callback(timer);
    auto* child = server_packet_field<std::uint8_t*>(timer, 8);
    while (child != nullptr) {
        reinterpret_cast<SessionTrackTimer*>(child)->dispatch_0050f500();
        child = server_packet_field<std::uint8_t*>(child, 12);
    }
}

// NR2003.exe 00509230, 38 bytes; 0052BE50, 39 bytes.
std::uint8_t __thiscall SessionTrackModel::needs_controller_update_00509230(void* value, std::uint32_t tick) {
    const auto index = server_packet_field<std::uint32_t>(static_cast<std::uint8_t*>(value), 0x5B2);
    return ((index * 7u + tick) & 31u) == 0;
}
std::uint32_t __thiscall SessionTrackModel::needs_update_0052be50(std::uint32_t tick) {
    auto* model = reinterpret_cast<std::uint8_t*>(this);
    const auto index = server_packet_field<std::uint32_t>(model, 0x5B2);
    return ((index + tick) & 7u) == 0 || server_packet_field<std::uint8_t>(model, 0x16B9) != 0;
}

static void track_model_callback(std::uint8_t* model, std::uint32_t field, std::uint32_t slot) {
    auto* receiver = server_packet_field<std::uint8_t*>(model, field);
    auto* table = server_packet_field<std::uint8_t*>(receiver, 0);
    using Callback = void (__fastcall*)(void*, void*, void*);
    server_packet_field<Callback>(table, slot)(receiver, nullptr, model);
}

// NR2003.exe 0050F010, 373 bytes. Each model-pointer reload follows the native callback boundary.
void __cdecl update_session_track_0050f010() {
    update_session_input_005af840();
    session_track_noop_0050f4f0();
    update_track_models_0052c640();
    auto& ticks = *reinterpret_cast<volatile std::uint32_t*>(track_timer_tick_00b93298);
    const auto tick = ticks + 1u;
    ticks = tick;
    if (tick % server_packet_field<std::uint32_t>(track_timer_root_00b9300c, 0) == 0) {
        using Callback = void (__cdecl*)(void*);
        const auto callback = server_packet_field<Callback>(track_timer_root_00b9300c, 4);
        if (callback != nullptr) callback(track_timer_root_00b9300c);
        auto* timer = server_packet_field<std::uint8_t*>(track_timer_root_00b9300c, 8);
        while (timer != nullptr) {
            reinterpret_cast<SessionTrackTimer*>(timer)->dispatch_0050f500();
            timer = server_packet_field<std::uint8_t*>(timer, 12);
        }
    }
    void* cursor = nullptr;
    while (nr::physics::next_enabled_model_004f5f70(&cursor)) {
        auto* model = *reinterpret_cast<std::uint8_t* volatile*>(&cursor);
        if (server_packet_field<std::uint8_t>(model, 0x59B) == 0) continue;
        if (server_packet_field<std::uint32_t>(model, 4) != 0) {
            track_model_callback(model, 0x13B3, 0x24);
            const auto now = server_simulation_tick_00546840();
            model = *reinterpret_cast<std::uint8_t* volatile*>(&cursor);
            if (reinterpret_cast<SessionTrackModel*>(model)->needs_update_0052be50(now)) {
                model = *reinterpret_cast<std::uint8_t* volatile*>(&cursor);
                reinterpret_cast<SessionTrackModel*>(model)->update_0052b930();
            }
            model = *reinterpret_cast<std::uint8_t* volatile*>(&cursor);
            reinterpret_cast<SessionTrackModel*>(model)->finish_0052b520();
            model = *reinterpret_cast<std::uint8_t* volatile*>(&cursor);
        }
        track_model_callback(model, 0x13A7, 8);
        model = *reinterpret_cast<std::uint8_t* volatile*>(&cursor);
        auto* controller = server_packet_field<SessionTrackModel*>(model, 0x13A3);
        const auto now = server_simulation_tick_00546840();
        model = *reinterpret_cast<std::uint8_t* volatile*>(&cursor);
        if (controller->needs_controller_update_00509230(model, now)) {
            model = *reinterpret_cast<std::uint8_t* volatile*>(&cursor);
            track_model_callback(model, 0x13A3, 0x1C);
            model = *reinterpret_cast<std::uint8_t* volatile*>(&cursor);
            track_model_callback(model, 0x13A3, 4);
        }
    }
    cursor = nullptr;
    while (nr::physics::next_enabled_model_004f5f70(&cursor)) {
        auto* model = *reinterpret_cast<std::uint8_t* volatile*>(&cursor);
        if (server_packet_field<std::uint8_t>(model, 0x59B) == 0) continue;
        track_model_callback(model, 0x13A7, 12);
        model = *reinterpret_cast<std::uint8_t* volatile*>(&cursor);
        auto& flags = server_packet_field<std::uint32_t>(model, 0x139F);
        flags = flags & 0xEFFFFFEFu;
    }
}
}
