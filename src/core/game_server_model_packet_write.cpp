#include "game_server_model_updates.h"
#include "x87_trig.h"
#include "../physics/track_coordinates.h"
#include <intrin.h>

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
    __asm__ volatile("fmuls %1" : "+t"(value) : "m"(scale));
    return value;
}

void write_model_component(std::uint8_t* damage, std::uint8_t* object, std::uint32_t source, std::uint32_t target) {
    auto value = binding_load_float(server_packet_field<float>(damage, source));
    unsigned short status;
    __asm__ volatile("fcoms %2; fnstsw %%ax" : "=a"(status), "+t"(value) : "m"(one));
    if ((status & 0x4100u) == 0) value = one;

    auto* const component = server_packet_field<std::uint8_t*>(object, target);
    __asm__ volatile("fsts %1" : "+t"(value), "=m"(server_packet_field<float>(component, 0x3c)));
    const auto scaled = multiply(binding_load_float(server_packet_field<float>(component, 0x38)),
        server_packet_field<float>(component, 0x20));
    auto factor = value * scaled;
    __asm__ volatile("fsubrs %1" : "+t"(factor) : "m"(one));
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
}
