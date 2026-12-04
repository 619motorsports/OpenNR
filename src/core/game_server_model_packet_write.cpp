#include "game_server_model_updates.h"
#include "x87_trig.h"
#include "../physics/track_coordinates.h"
#include <intrin.h>

#if defined(NR2003_SERVER_FOREGROUND)
#include "../graphics/main_model_render_selection.h"
#include "../network/server_context_protocol.h"
#endif

#pragma STDC FENV_ACCESS ON

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
#define WRITE_MODEL_PACKET write_session_model_packet_0054abe0
#define REFRESH_BANK refresh_005777c0
#else
namespace nr2003::core {
#define WRITE_MODEL_PACKET write_session_model_packet_0054b0d0
#define REFRESH_BANK refresh_00577cb0
#endif
namespace {
using core::binding_load_float;
using core::binding_store_float;
using core::server_packet_field;
#if defined(NR2003_SERVER_FOREGROUND)
constexpr float one = 1.0f;
#else
const auto& one = nr::physics::track_one_006e97d8;
#endif

long double multiply(long double value, const volatile float& scale) {
    return value * binding_load_float(scale);
}

void write_model_component(std::uint8_t* damage, std::uint8_t* object, std::uint32_t source, std::uint32_t target) {
    auto value = binding_load_float(server_packet_field<float>(damage, source));
    if (value > static_cast<long double>(one)) value = static_cast<long double>(one);

    auto* const component = server_packet_field<std::uint8_t*>(object, target);
    binding_store_float(component + 0x3c, value);
    const auto scaled = multiply(binding_load_float(server_packet_field<float>(component, 0x38)),
        server_packet_field<float>(component, 0x20));
    const auto factor = static_cast<long double>(one) - value * scaled;
    for (std::uint32_t i = 0; i != 12; i += 4)
        binding_store_float(component + 0x24 + i, multiply(factor, server_packet_field<float>(component, 0x14 + i)));
}
}

// Main 0054B0D0 / Server 0054ABE0. Read the live enable byte after all four flag stores.
void __cdecl WRITE_MODEL_PACKET(void* damage, void* object, std::uint32_t) {
    const auto* const home = static_cast<const volatile std::uint8_t*>(_AddressOfReturnAddress());
    auto* const input = static_cast<std::uint8_t*>(damage);
    auto* const output = static_cast<std::uint8_t*>(object);
    for (std::uint32_t index = 0; index < 4; ++index) {
        const auto value = server_packet_field<std::uint8_t>(input, 2);
        auto* component = server_packet_field<std::uint8_t*>(output, 0x18u + index * 4u);
        const auto mask = 3u << (index * 2u);
        server_packet_field<std::uint8_t>(component, 0x40) = (value & mask) == mask;
    }
    if (home[12] == 0) return;
    for (std::uint32_t index = 0; index < 5; ++index)
        write_model_component(input, output, 0x14u + index * 4u, index == 0 ? 0x38u : 0x24u + index * 4u);
    static_cast<ServerBankModel*>(object)->REFRESH_BANK();
}

#if defined(NR2003_SERVER_FOREGROUND)
extern std::uint8_t server_zero_state_00760000[0x84f000];

namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;

constexpr auto reserved_damage = __builtin_bit_cast(float, 0x40000000u); // 006E94A0
constexpr auto one_third = __builtin_bit_cast(float, 0x3eaaaaabu);       // 006F39D0
constexpr auto one_sixty_third = __builtin_bit_cast(float, 0x3c820821u); // 006F4834

__forceinline void store_damage_ratio(volatile float& target, std::uint64_t value, Word divisor) {
    target = static_cast<float>(static_cast<long double>(static_cast<std::int64_t>(value))
                                / static_cast<long double>(static_cast<std::int32_t>(divisor)));
}

template<class Integer>
__forceinline void store_scaled_damage(volatile float& target, Integer value, const volatile float& scale) {
    if constexpr (sizeof(Integer) == sizeof(Word)) {
        target = static_cast<float>(static_cast<long double>(static_cast<std::int32_t>(value))
                                    * static_cast<long double>(scale));
    } else {
        target = static_cast<float>(static_cast<long double>(static_cast<std::int64_t>(value))
                                    * static_cast<long double>(scale));
    }
}

// 0054AF20. 006F46B8 has eleven 21-byte rows, with a reserved top code in the first seven.
__declspec(noinline) void __thiscall expand_model_damage_0054af20(Byte* damage) {
    for (unsigned i = 0; i != 11; ++i) {
        const Word mask = i == 10 ? 3u : 7u;
        const auto value = (server_packet_field<Word>(damage, 8) >> (3 * i)) & mask;
        auto& target = server_packet_field<float>(damage, 0x10 + 4 * i);
        if (i < 7 && value == mask) {
            target = reserved_damage;
        } else {
            store_damage_ratio(target, value, mask - (i < 7));
        }
    }
    for (unsigned i = 0; i != 4; ++i) {
        const auto pairs = (server_packet_field<Word>(damage, 4) >> 7) & 0xffu;
        const auto value = (pairs >> (2 * i)) & 3u;
        store_scaled_damage(server_packet_field<float>(damage, 0x3c + 4 * i),
            static_cast<std::uint64_t>(value), one_third);
    }
    store_scaled_damage(server_packet_field<float>(damage, 0x4c),
        static_cast<Word>(server_packet_field<std::uint16_t>(damage, 0) >> 14), one_third);
    store_scaled_damage(server_packet_field<float>(damage, 0x50),
        (server_packet_field<std::uint16_t>(damage, 2) >> 12) & 3u, one_third);
    store_scaled_damage(server_packet_field<float>(damage, 0x54),
        static_cast<Word>(server_packet_field<std::uint16_t>(damage, 2) >> 14), one_third);
    store_scaled_damage(server_packet_field<float>(damage, 0x58),
        static_cast<std::uint64_t>(server_packet_field<Word>(damage, 0xc) & 0x3fu), one_sixty_third);
    store_scaled_damage(server_packet_field<float>(damage, 0x5c),
        static_cast<std::uint64_t>((server_packet_field<Word>(damage, 0xc) >> 6) & 3u), one_third);
    store_scaled_damage(server_packet_field<float>(damage, 0x60),
        static_cast<std::uint64_t>((server_packet_field<Word>(damage, 0xc) >> 8) & 3u), one_third);
    server_packet_field<Word>(damage, 0x64) = 0;
}
}

// 005479F0.
__declspec(noinline) void __cdecl reset_packed_damage_packet_005479f0(Byte* damage, Word index) {
    for (unsigned offset = 0; offset != 0x10; offset += 4)
        server_packet_field<Word>(damage, offset) = 0;
    set_packet_count_005c3180(damage, 0x10);
    const auto packed = server_packet_field<Word>(damage, 4);
    server_packet_field<Word>(damage, 4) = packed ^ ((packed ^ index) & 0x7fu);
}

// 0054AED0.
__declspec(noinline) void __thiscall reset_model_damage_packet_0054aed0(Byte* damage, Word index) {
    reset_packed_damage_packet_005479f0(damage, index);
    expand_model_damage_0054af20(damage);
}

// 00562B90.
__declspec(noinline) void __cdecl stage_provider_00562b90(void* model_arg, Word flag_word) {
    const auto flag = static_cast<Byte>(flag_word & 0xffu);
    auto* const model = static_cast<Byte*>(model_arg);
    if (flag != 0) {
        server_packet_field<Word>(model, 0x15b4) = 0; // 00562B80
        const auto index = server_packet_field<Word>(model, 0x5b2);
        reset_model_damage_packet_0054aed0(model + 0x1493, index); // 005928C0 supplies this address.
    }
    const auto index = server_packet_field<Word>(model, 0x5b2);
    server_packet_field<Word>(model, 0x148f) = 0;
    server_packet_field<Word>(model, 0x1487) = 0;
    server_packet_field<Word>(model, 0x148b) = 0;
    if (index != selected_model_index_0055a610()) return;
    auto* destination = server_packet_field<void*>(server_zero_state_00760000, 0x00c7d7ccu - 0x00760000u);
    if (destination == nullptr) return;

    write_session_model_packet_0054abe0(model + 0x1493, destination, 1u);
}
#endif
}
