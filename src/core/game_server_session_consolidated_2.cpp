#include "game_server_session_control.h"
#include "../network/socket_service.h"

// === src/core/game_server_session_clock.cpp ===
namespace nr2003::core {
namespace {
template<class T=std::uint32_t> volatile T& field(void* base,std::uint32_t offset=0) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(base)+offset);
}
}
// Main 00544B90, 27 bytes. Publish the increment before its unsigned range check.
std::uint32_t __cdecl advance_server_generation_00544b90() {
    const auto next=field(game_server_active_0074c86c)+1u;
    field(game_server_active_0074c86c)=next;
    if (next<=15u) return next;
    field(game_server_active_0074c86c)=1;return 1;
}
// Main 0056E150, 17 bytes. A nonnegative limit receives no store.
std::int32_t __cdecl server_session_switch_limit_0056e150() {
    const auto value=field<std::int32_t>(server_session_switch_limit_0074ee88);
    if (value>=0) return value;
    field(server_session_switch_limit_0074ee88)=0;return 0;
}
// Main 005A1980, 15 bytes. Native code defines the complete EAX predicate.
std::uint32_t __fastcall ServerSessionControlModel::active_005a1980() {return field<std::int32_t>(this,0x5b6)<=10;}
// Main 005A1920, 87 bytes. Read both old words before the native stores that follow them.
void __thiscall ServerSessionControlModel::shift_ticks_005a1920(std::uint32_t delta) {
    const auto value=network::count10_005cebb0(field(this,0x5bf)+delta);
    const auto first=field<std::uint16_t>(this,0x603);
    const auto changed=((value*2u)^first)&0x7feu;
    field(this,0x5bf)=value;
    const auto second=field<std::uint16_t>(this,0x5c5);
    field<std::uint16_t>(this,0x603)=static_cast<std::uint16_t>(changed^first);
    field<std::uint16_t>(this,0x5c5)=static_cast<std::uint16_t>(((second^value)&0x3ffu)^second);
}
// Main 00546590, 73 bytes. The model is read again after its active predicate.
void __cdecl restart_server_model_clock_00546590(std::uint8_t* context) {
    const auto index=static_cast<std::uint32_t>(network::context_index_005c2e10(context));
    auto* record=reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(game_server_records_00be11a7)+index*0x3ecu);
    auto* model=field<ServerSessionControlModel*>(record);
    if (!model || !model->active_005a1980()) return;
    const auto delta=field(game_server_packet_value_00be1010);
    field<ServerSessionControlModel*>(record)->shift_ticks_005a1920(delta);
}
#pragma runtime_checks("", off)
// Main 005465E0, 104 bytes. Capture the clock delta across both phase providers.
void __cdecl restart_server_clock_005465e0() {
    const auto now=static_cast<std::uint32_t>(network::server_count_005f7cc0());
    const auto delta=now+1u-field(game_server_packet_count_00bebca8);
    field(game_server_packet_value_00be1010)=delta;
    set_game_server_phase_00544e70(2);
    set_server_phase_count_00544ea0(1);
    for (std::uint32_t index=0;index<48;++index)
        reinterpret_cast<ServerSessionAuxiliary*>(nr::physics::model_aux_records_00b32e20[index])->shift_ticks_005a0b20(delta);
    visit_server_state_contexts_00544de0(set_server_pending_packet_00546500);
    visit_server_state_contexts_00544de0(restart_server_model_clock_00546590);
}
// Main 00546820, nine bytes; 00546830, nine bytes.
std::uint32_t __cdecl wait_server_phase_00546820() {
    set_server_phase_count_00544ea0(3);
    return 3;
}
std::uint32_t __cdecl resume_server_phase_00546830() {
    set_server_phase_count_00544ea0(2);
    return 2;
}
}
#pragma runtime_checks("", restore)

// === src/core/game_server_session_level.cpp ===
#include "game_server_session_advance_internal.h"
#include <cmath>
#include <cstring>

namespace nr2003::core {
using namespace session_advance_detail;
using nr::physics::track_constant_006e9808;
using nr::physics::track_half_006ea44c;
using nr::physics::track_edge_constant_006ea668;

const double session_advance_cosine_scale_006ee720 = 0x1.921fb53c8d4f1p+1;
static const float session_advance_phase_frequency_006f53c0 = 0x1.555556p-4f;

namespace {
U read_level_protected_u32(void* object, U base_offset) {
    auto* lock_address = reinterpret_cast<std::uint8_t*>(object) + base_offset + 0xc;
    network::lock_protected_005f5890(lock_address);
    auto* encoded = word<U*>(object, base_offset);
    auto* key = word<U*>(object, base_offset + 8);
    const U result = word(encoded) ^ word(key);
    network::unlock_protected_005f58a0(lock_address);
    return result;
}

float read_level_protected_f32(void* object, U base_offset) {
    const U bits = read_level_protected_u32(object, base_offset);
    float value = 0.0f;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}
} // namespace

// Main 005A4B10, 420 bytes.
void __fastcall update_session_level_005a4b10(void* object, void*, U session, U time_low, U time_high, U track) {
    const std::uint64_t time_bits = (static_cast<std::uint64_t>(time_high) << 32) | time_low;
    double time_val = 0.0;
    std::memcpy(&time_val, &time_bits, sizeof(time_val));
    const float time_hours = static_cast<float>(time_val * session_advance_time_scale_006ee698);

    const U variant = read_level_protected_u32(object, 0x2bc);
    const auto shifted_session = static_cast<std::int32_t>(session + (variant != 0 ? 6u : 0u));
    const float blend = static_cast<float>(
        (std::cos((static_cast<double>(shifted_session) + time_hours) *
                  session_advance_phase_frequency_006f53c0 *
                  session_advance_cosine_scale_006ee720) +
         *reinterpret_cast<const double*>(track_constant_006e9808)) *
        track_half_006ea44c);

    const float low_temp_1 = read_level_protected_f32(object, 0x184);
    const float high_temp = read_level_protected_f32(object, 0x158);
    const float low_temp_2 = read_level_protected_f32(object, 0x184);

    const double exact_time = static_cast<double>(static_cast<std::int32_t>(session)) + time_hours;
    const float session_time = static_cast<float>(exact_time);
    const auto hour_index = static_cast<std::int32_t>(exact_time);

    const auto random_uniform =
        reinterpret_cast<double(__cdecl*)(std::uint32_t)>(&random_uniform_005f56b0);
    const double edge_half = *reinterpret_cast<const double*>(track_edge_constant_006ea668);
    const float spread = word<float>(reinterpret_cast<void*>(track), 4);

    seed_random_005f5650(
        static_cast<std::int32_t>(word(object, 0x154) + static_cast<U>(hour_index)),
        word(object, 0x2b8));
    const float noise_a = static_cast<float>(
        ((random_uniform(word(object, 0x2b8)) - edge_half) * spread) * 2.0);

    seed_random_005f5650(
        static_cast<std::int32_t>(word(object, 0x154) + static_cast<U>(hour_index) + 1u),
        word(object, 0x2b8));
    const double noise_b = ((random_uniform(word(object, 0x2b8)) - edge_half) * spread) * 2.0;

    const double frac = static_cast<double>(session_time) - static_cast<double>(hour_index);
    const double noise =
        std::sin(frac * session_advance_sine_scale_006ee718) * (noise_b - noise_a) + noise_a;
    const double base_temp =
        (static_cast<double>(high_temp) - low_temp_2) * blend + low_temp_1;
    word<float>(object, 0x108) = static_cast<float>(base_temp + noise);
}
}
