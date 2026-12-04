#pragma runtime_checks("", off)
#include "embedded_car_interface.h"
#include "game_server_receive.h"
#include "game_server_track_initialize.h"
#include "game_server_track_reset_providers.h"
#include "game_server_session_step.h"
#include "task_scheduler.h"
#include "physics/model_damage_input.h"
#include "physics/model_initialize.h"
#include "network/session_protected_double.h"

namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];
namespace {
#pragma pack(push, 1)
template<class T> struct Packed { T value; };
#pragma pack(pop)
template<class T = std::uint32_t>
T read_car_word(const void* model, unsigned offset) {
    return reinterpret_cast<const volatile Packed<T>*>(
        static_cast<const std::uint8_t*>(model) + offset)->value;
}
template<class T>
void write_car_word(void* object, unsigned offset, T value) {
    reinterpret_cast<volatile Packed<T>*>(
        static_cast<std::uint8_t*>(object) + offset)->value = value;
}

template<class T>
void replace_car_packet_bits(std::uint8_t* packet, unsigned offset, unsigned shift,
                             std::uint32_t mask, std::uint32_t value) {
    const auto current = static_cast<std::uint32_t>(read_car_word<T>(packet, offset));
    write_car_word(packet, offset, static_cast<T>(
        (current & ~mask) | ((value << shift) & mask)));
}
}

// Main 004F6200. Restore samples before resetting an active car.
std::uint32_t __fastcall update_embedded_car_004f6200(void* car) {
    if (read_car_word<std::uint8_t>(car, 0x59b)) {
        const auto row = read_car_word(car, 0x5b2);
        auto* const samples = reinterpret_cast<std::uint8_t*>(nr::physics::model_aux_records_00b32e20) +
            row * 0x32cu + 0x0cc;
        if (read_car_word(read_car_word<const void*>(car, 0x13a7), 8) == 1 &&
            read_car_word(samples, 0x19c) == 0)
            restore_car_samples_005f6020(samples);
        return static_cast<TrackInitialModel*>(car)->reset_0052d910(0);
    }
    const auto row = read_car_word(car, 0x5b2);
    const auto selected = static_cast<std::uint32_t>(selected_server_model_0055ab00());
    if (row != selected) return selected;
    if (!read_car_word(car, 4)) return 0;
    std::uint8_t packet[0x40];
    build_embedded_car_packet_005a2040(packet);
    return static_cast<ServerModelReceiver*>(car)->receive_extended_005a1740(packet);
}
// Main 004F62D0, 14 bytes.
std::uint32_t __fastcall restore_embedded_car_damage_004f62d0(void* car) {
    nr::physics::restore_model_damage_00567660(
        static_cast<int>(read_car_word<std::uint32_t>(car, 0x5b2)));
    return 0;
}
// Main 005A2040 builds the embedded-car packet.
void __cdecl build_embedded_car_packet_005a2040(void* output) {
    auto* const packet = static_cast<std::uint8_t*>(output);
    const auto model_index = selected_server_model_0055ab00();

    network::set_packet_count_005c3670(packet, 0x20u);
    const auto header = read_car_word<std::uint8_t>(packet, 0);
    write_car_word(packet, 0, static_cast<std::uint16_t>((header & 0x3fu) | 0xc0u));

    const bool server_mode = in_server_005f8890();
    const auto tick = server_mode
        ? server_simulation_tick_00546840()
        : static_cast<std::uint32_t>(network::background_count_005f7cb0());
    const auto tick_count = network::count10_005cebb0(tick);
    replace_car_packet_bits<std::uint16_t>(packet, 2, 0, 0x03ffu, tick_count);

    auto* const model = server_mode
        ? nr::physics::get_model_record_004f5970(model_index)
        : server_model_interface_00562f70(static_cast<std::uint32_t>(model_index));
    auto* const frame = read_car_word<std::uint8_t*>(model, 0x5ae);
    const auto row = read_car_word<std::uint32_t>(model, 0x5b2);
    replace_car_packet_bits<std::uint32_t>(packet, 0x3c, 0, 0x7fu, row);

    auto* const model_interface =
        server_model_interface_00562f70(static_cast<std::uint32_t>(model_index));
    const auto position = read_car_word<float>(model_interface, 0x1510);
    const auto packed_position =
        pack_track_reset_value_005beac0(track_reset_descriptor_00e0b704, position);
    replace_car_packet_bits<std::uint16_t>(packet, 2, 10, 0x7c00u,
        static_cast<std::uint32_t>(packed_position));

    replace_car_packet_bits<std::uint16_t>(packet, 2, 15, 0x8000u,
        car_packet_flag_00555120());

    volatile float rate_sample = car_packet_x87_00554fa0();
    const auto packed_rate =
        pack_track_reset_value_005beac0(track_reset_descriptor_00e0b6dc, rate_sample);
    replace_car_packet_bits<std::uint32_t>(packet, 0x3c, 7, 0x3f80u,
        static_cast<std::uint32_t>(packed_rate));

    replace_car_packet_bits<std::uint32_t>(packet, 0x3c, 31, 0x80000000u,
        read_car_word<std::uint32_t>(main_zero_state_00761000, 0x00c0819cu - 0x00761000u));
    replace_car_packet_bits<std::uint32_t>(packet, 0x3c, 14, 0x1c000u,
        car_packet_mode_00555060());

    const auto high_motion = car_packet_value_005550c0();
    const auto low_motion = car_packet_convert_005550a0();
    const auto near_zero_motion = car_packet_convert_00555080();
    const auto motion_state = car_packet_convert_005a2250(
        near_zero_motion, low_motion, high_motion);
    replace_car_packet_bits<std::uint32_t>(packet, 0x3c, 17, 0x60000u, motion_state);

    volatile float clamped_rate = car_packet_x87_00554f10();
    const auto packed_clamped_rate =
        pack_track_reset_value_005beac0(track_reset_descriptor_00e0b6c0, clamped_rate);
    replace_car_packet_bits<std::uint32_t>(packet, 0x3c, 19, 0x1ff80000u,
        static_cast<std::uint32_t>(packed_clamped_rate));
    replace_car_packet_bits<std::uint32_t>(packet, 0x3c, 29, 0x60000000u,
        car_packet_mode_005a1de0());

    write_car_word(packet, 0x38, read_car_word<std::uint32_t>(frame, 0x54));
    write_car_word(packet, 0x04, read_car_word<std::uint32_t>(frame, 0x00));
    write_car_word(packet, 0x08, read_car_word<std::uint32_t>(frame, 0x04));
    write_car_word(packet, 0x0c, read_car_word<std::uint32_t>(frame, 0x08));
    write_car_word(packet, 0x10, read_car_word<std::uint32_t>(frame, 0x7c));
    write_car_word(packet, 0x14, read_car_word<std::uint32_t>(frame, 0x80));
    write_car_word(packet, 0x18, read_car_word<std::uint32_t>(frame, 0x84));
    write_car_word(packet, 0x1c, read_car_word<std::uint32_t>(frame, 0x88));
    write_car_word(packet, 0x20, read_car_word<std::uint32_t>(frame, 0x0c));
    write_car_word(packet, 0x24, read_car_word<std::uint32_t>(frame, 0x10));
    write_car_word(packet, 0x28, read_car_word<std::uint32_t>(frame, 0x14));
    write_car_word(packet, 0x2c, read_car_word<std::uint32_t>(frame, 0x8c));
    write_car_word(packet, 0x30, read_car_word<std::uint32_t>(frame, 0x90));
    write_car_word(packet, 0x34, read_car_word<std::uint32_t>(frame, 0x94));
}
}
