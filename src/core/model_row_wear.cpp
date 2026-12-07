#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#include "model_row_condition.h"
#include "game_main.h"
#include "crt_curve_math.h"
#include "game_server_session_transition.h"
#include "game_server_track_updates.h"
#include "random.h"
#include "game_server_session_configure.h"
#include "server_material_state.h"
#include "graphics/main_model_render_particles.h"
#include "graphics/main_model_render_selection.h"
#include "network/context_protected_values.h"
#include "network/context_protocol.h"
#include "network/session_protected_double.h"
#include "physics/model_wear.h"
#include "physics/tire_condition.h"
#include <cmath>
#include <cstring>
#include <intrin.h>

#pragma runtime_checks("", off)

namespace nr2003::core {
double __cdecl server_random_uniform_005f51c0(std::uint32_t index);
}

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
const std::uint8_t* __cdecl background_configuration_0055a190();
#define ROW_WEAR_ENTRY update_damage_0054e500
#define ROW_WEAR_SESSION load_session_float_0054f660
#define ROW_WEAR_STORE store_protected_float_0051bf00
#define ROW_WEAR_RATE track_tire_wear_value_0050fb90
#define ROW_WEAR_POWER particle_power_x87
#define ROW_WEAR_RANDOM server_random_uniform_005f51c0
#define ROW_WEAR_GRIP tire_wear_grip_0054ea20
#define ROW_WEAR_SET_LANE set_surface_state_0054b480
#else
namespace nr2003::core {
using nr::physics::tire_wear_grip;
using nr::physics::track_tire_wear_value_00510080;
#define ROW_WEAR_ENTRY update_damage_0054e9f0
#define ROW_WEAR_SESSION load_session_float_0054fb50
#define ROW_WEAR_STORE store_protected_float_0051c3f0
#define ROW_WEAR_RATE track_tire_wear_value_00510080
#define ROW_WEAR_POWER crt_x87_pow_006c5c40
#define ROW_WEAR_RANDOM random_uniform_005f56b0
#define ROW_WEAR_GRIP tire_wear_grip
#define ROW_WEAR_SET_LANE set_surface_state_0054b970
#endif
namespace {
using Word = std::uint32_t;
#if defined(NR2003_SERVER_FOREGROUND)
using core::server_random_uniform_005f51c0;
constexpr auto enter_lock = lock_protected_005f53a0;
constexpr auto leave_lock = unlock_protected_005f53b0;
constexpr auto timestamp = rdtsc_005cf80c;
constexpr auto refill_key = refill_key_004f63d0;
constexpr auto relocate = relocate_protected_0051c0e0;
constexpr auto model_lookup = model_render_record_00562a80;
constexpr auto selected_model = selected_model_index_0055a610;
constexpr auto configuration = background_configuration_0055a190;
auto* wear_mask() { return protected_values::mask(); }
auto& wear_fault() { return *protected_values::fault(); }
#else
using network::store_protected_float_0051c3f0;
constexpr auto enter_lock = network::lock_protected_005f5890;
constexpr auto leave_lock = network::unlock_protected_005f58a0;
constexpr auto timestamp = rdtsc_005cfcfc;
constexpr auto refill_key = network::refill_key_004f68c0;
constexpr auto relocate = network::relocate_protected_0051c5d0;
constexpr auto model_lookup = server_model_interface_00562f70;
constexpr auto selected_model = selected_server_model_0055ab00;
constexpr auto configuration = background_configuration_0055a680;
constexpr auto selected_session_kind = network::selected_session_kind_00567280;
auto* wear_mask() { return &network::protected_mask_00f72118; }
volatile auto& wear_fault() { return network::protected_fault_00f7212c; }
#endif
using network::xor_bytes_00425e80;

const Word one = 0x3f800000;
const Word zero = 0;
const Word threshold_blend = 0x3e3851ec;
const Word load_limit = 0x41700000;
const Word load_scale = 0x41800000;
const std::uint64_t wear_step_scale = 0x3f7eb851eb851eb8ull;
const Word failure_threshold = 0x3f28f5c3;
const std::uint64_t failure_exponent = 0x3fc9999999999998ull;
const Word failure_scale = 0x3eae147a;
const std::uint64_t probability_one = 0x3ff0000000000000ull;
constexpr Word failed_grip = 0x3f19999a;

#pragma pack(push, 1)
template<class T> struct Packed { T value; };
struct ProtectedWear {
    Word* volatile data;
    Word* volatile check;
    Word* volatile key;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(ProtectedWear) == 12), "");

template<class T = Word>
volatile T& field(const void* base, Word offset = 0) {
    return reinterpret_cast<volatile Packed<T>*>(nr::platform::ptr_to_u32(base) + offset)->value;
}

float bits_to_float(Word bits) {
    float value;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

Word float_to_bits(float value) {
    Word bits;
    std::memcpy(&bits, &value, sizeof(bits));
    return bits;
}

double bits_to_double(std::uint64_t bits) {
    double value;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

#if defined(NR2003_SERVER_FOREGROUND)
std::uint8_t* state(Word address) {
    return server_zero_state_00760000 + (address - 0x00760000u);
}

// 00566D90 -> 0055A210 -> 0055A1B0. Do not use the replay selection.
std::int32_t selected_session_kind() {
    const auto* selector = state(0xc05848);
    const auto base = nr::platform::ptr_to_u32(state(0xc05a05));
    const Word packet = field(selector) == 0xffffffffu ? 0u : base + field(selector) * 8u;
    return static_cast<std::int32_t>(field<std::int16_t>(reinterpret_cast<const void*>(packet)));
}
#endif

void decode_wear(ProtectedWear* record, Word* destination) {
    auto* lock = reinterpret_cast<std::uint8_t*>(record) + sizeof(ProtectedWear);
    enter_lock(lock);
    const auto* key = record->key;
    const auto* data = record->data;
    xor_bytes_00425e80(record, nullptr, destination, data, key, 4);
    leave_lock(lock);
}

// Both forced-failure branches publish 1.0 through the original argument homes.
void publish_failed_wear(ProtectedWear* record, volatile Word* home) {
    home[1] = one;
    auto* lock = reinterpret_cast<std::uint8_t*>(record) + sizeof(ProtectedWear);
    enter_lock(lock);
    const auto* check = record->check;
    xor_bytes_00425e80(record, nullptr, const_cast<Word*>(home), check, wear_mask(), 4);
    const auto* checked_data = record->data;
    const Word decoded = home[0];
    if (decoded != field(checked_data)) {
        Word stamp;
        do {
            stamp = static_cast<Word>(timestamp());
            wear_fault() = stamp;
        } while (stamp == 0);
    }
    if ((static_cast<Word>(timestamp()) & 0x3fu) == 0) {
        auto* key = record->key;
        refill_key(record, nullptr, key, 4);
    }
    const auto* key = record->key;
    auto* data = record->data;
    xor_bytes_00425e80(record, nullptr, data, const_cast<Word*>(home + 1), key, 4);
    data = record->data;
    auto* new_check = record->check;
    xor_bytes_00425e80(record, nullptr, new_check, wear_mask(), data, 4);

    if ((static_cast<Word>(timestamp()) & 0x3ffu) == 0)
        record->key = static_cast<Word*>(relocate(record, nullptr, record->key));
    if ((static_cast<Word>(timestamp()) & 0x1ffu) == 0)
        record->data = static_cast<Word*>(relocate(record, nullptr, record->data));
    if ((static_cast<Word>(timestamp()) & 0x7ffu) == 0)
        record->check = static_cast<Word*>(relocate(record, nullptr, record->check));
    leave_lock(lock);
}
} // namespace

#if defined(NR2003_SERVER_FOREGROUND)
// Server 0054B480. High input bits can set other low lanes.
void __thiscall ModelDamageState::set_surface_state_0054b480(Word index, Word value) {
    const auto shift = (index * 2u) & 31u;
    auto& flags = field<std::uint16_t>(this, 2);
    const auto kept = flags & (~(3u << shift) | 0xf000u);
    flags = static_cast<std::uint16_t>(kept | ((value << shift) & 0xfffu));
}

// Server 0054EA20. Round the power before scaling.
float __cdecl tire_wear_grip_0054ea20(Word wear) {
    const double base = static_cast<double>(bits_to_float(wear));
    const float powered = static_cast<float>(
        std::pow(base, static_cast<double>(track_tire_wear_exponent_0074aa4c)));
    return static_cast<float>(
        1.0 - static_cast<double>(track_tire_wear_loss_0074aa48) *
                  static_cast<double>(powered));
}
#endif

// Main 0054E9F0 and Server 0054E500. Keep the native Float32 stores.
__declspec(noinline) void __thiscall ModelRowCondition::ROW_WEAR_ENTRY(Word, Word) {
    auto* home = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    auto* row = reinterpret_cast<std::uint8_t*>(this);
    auto* record = reinterpret_cast<ProtectedWear*>(row + 0x74);

    auto* model = model_lookup(selected_model());
    using ReadDamagePacket = ModelDamageState* (__thiscall*)(void*);
    const auto* methods = *reinterpret_cast<const ReadDamagePacket* const*>(model);
    auto* packet = methods[2](model);
    const auto lanes = field<std::uint16_t>(packet, 2) & 0xfffu;
    const auto index = field<std::uint8_t>(row, 0x6c);
    const auto lane = (lanes >> ((index * 2u) & 31u)) & 3u;
    if (lane >= 2) {
        field(row) = 0;
        publish_failed_wear(record, home);
        field(row, 0xcc) = failed_grip;
        return;
    }

    const double base_multiplier = selected_session_kind() == 5
        ? 1.0
        : static_cast<double>((field(configuration(), 0x50) & 3u) + 1u);
    float increment = static_cast<float>(
        base_multiplier * static_cast<double>(bits_to_float(field(row, 0x40))));
    const float base_temp = bits_to_float(field(row, 0x54));
    const float ceiling_temp = bits_to_float(field(row, 0x58));
    const float threshold = static_cast<float>(
        static_cast<double>(base_temp) -
        (static_cast<double>(ceiling_temp) - static_cast<double>(base_temp)) *
            static_cast<double>(bits_to_float(threshold_blend)));

    float peak = static_cast<float>(ROW_WEAR_SESSION(row + 0x160));
    if (ROW_WEAR_SESSION(row + 0x18c) > static_cast<double>(peak))
        peak = static_cast<float>(ROW_WEAR_SESSION(row + 0x18c));
    if (ROW_WEAR_SESSION(row + 0x1b8) > static_cast<double>(peak))
        peak = static_cast<float>(ROW_WEAR_SESSION(row + 0x1b8));

    if (peak > threshold) {
        const double scaled =
            (static_cast<double>(peak) - static_cast<double>(threshold)) *
            static_cast<double>(bits_to_float(field(row, 0x44)));
        double delta = scaled * scaled * scaled;
        const float load = bits_to_float(field(row, 0x2cc));
        if (load < bits_to_float(load_limit)) {
            delta *= (1.0 / (static_cast<double>(load) + 1.0)) *
                         static_cast<double>(bits_to_float(load_scale)) -
                     1.0;
        }
        increment = static_cast<float>(delta + static_cast<double>(increment));
    }

    const double wear_rate =
        static_cast<double>(ROW_WEAR_RATE()) *
        static_cast<double>(increment) *
        static_cast<double>(bits_to_float(home[1])) *
        bits_to_double(wear_step_scale);
    home[1] = float_to_bits(static_cast<float>(wear_rate));
    const double wear_delta = wear_rate * static_cast<double>(bits_to_float(home[0]));
    const float wear_delta_f = static_cast<float>(wear_delta);
    if (!(wear_delta > 0.0)) return;

    const float updated_wear = static_cast<float>(
        ROW_WEAR_SESSION(record) + static_cast<double>(wear_delta_f));
    (void)ROW_WEAR_STORE(record, nullptr, &updated_wear);

    Word decoded_bits = 0;
    decode_wear(record, &decoded_bits);
    if (bits_to_float(decoded_bits) > bits_to_float(failure_threshold)) {
        decode_wear(record, &decoded_bits);
        if (bits_to_float(decoded_bits) < 1.0f) {
            const double exponent =
                1.0 / ((static_cast<double>(bits_to_float(failure_scale)) /
                        static_cast<double>(bits_to_float(home[1]))) /
                       static_cast<double>(bits_to_float(home[0])));
            double chance = bits_to_double(probability_one) -
                            std::pow(bits_to_double(failure_exponent), exponent);
            if (lane == 1) chance += chance;
            const double roll =
                reinterpret_cast<double(__cdecl*)(std::uint32_t)>(&ROW_WEAR_RANDOM)(0);
            if (roll < chance) publish_failed_wear(record, home);
        }
    }

    auto* time_home = const_cast<Word*>(home);
    decode_wear(record, time_home);
    // C0 alone is set on both less-than and unordered. Read the value again.
    if (!(bits_to_float(*time_home) >= 1.0f)) {
        decode_wear(record, time_home);
        const Word grip_wear = *home;
#if defined(NR2003_SERVER_FOREGROUND)
        const float grip = ROW_WEAR_GRIP(grip_wear);
#else
        const float grip = ROW_WEAR_GRIP(bits_to_float(grip_wear));
#endif
        field(row, 0xcc) = float_to_bits(grip);
    } else {
        const Word wheel_index = field(row, 0x6c);
        field(row) = 0;
        packet->ROW_WEAR_SET_LANE(wheel_index, 2);
        *home = one;
        const float full_wear = 1.0f;
        (void)ROW_WEAR_STORE(record, nullptr, &full_wear);
        field(row, 0xcc) = failed_grip;
    }
}
} // namespace nr2003::{core, server}

#undef ROW_WEAR_ENTRY
#undef ROW_WEAR_SESSION
#undef ROW_WEAR_STORE
#undef ROW_WEAR_RATE
#undef ROW_WEAR_POWER
#undef ROW_WEAR_RANDOM
#undef ROW_WEAR_GRIP
#undef ROW_WEAR_SET_LANE

#pragma runtime_checks("", restore)
