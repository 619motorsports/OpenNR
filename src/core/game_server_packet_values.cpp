#include "game_server_session_transition.h"

#include <cstddef>

#pragma section(".rdata$session_packet_fields", read)

namespace nr2003::core {
namespace {
#pragma pack(push, 1)
struct SessionDamageField {
    std::uint32_t shift;
    std::uint32_t mask;
    std::uint8_t special;
    std::uint32_t position_bits[3];
};
#pragma pack(pop)

static_assert(sizeof(SessionDamageField) == 21 && alignof(SessionDamageField) == 1);
static_assert(offsetof(SessionDamageField, shift) == 0);
static_assert(offsetof(SessionDamageField, mask) == 4);
static_assert(offsetof(SessionDamageField, special) == 8);
static_assert(offsetof(SessionDamageField, position_bits) == 9);

constexpr std::uint8_t byte_at(std::uint32_t bits, unsigned index) {
    return static_cast<std::uint8_t>(bits >> (8 * index));
}
}

#define SESSION_PACKET_WORD(bits) byte_at(bits, 0), byte_at(bits, 1), byte_at(bits, 2), byte_at(bits, 3)
#define SESSION_DAMAGE_FIELD(shift, mask, special, x, y, z) \
    SESSION_PACKET_WORD(shift), SESSION_PACKET_WORD(mask), special, \
    SESSION_PACKET_WORD(x), SESSION_PACKET_WORD(y), SESSION_PACKET_WORD(z)

// Main 006F56B8..006F579E. The byte-view name keeps the link ABI. The section is read-only.
alignas(8) __declspec(allocate(".rdata$session_packet_fields")) std::uint8_t session_packet_fields_006f56b8[] = {
    SESSION_DAMAGE_FIELD( 0, 7, 1, 0xc0175f64u, 0xbcee3f78u, 0x3e5098d5u),
    SESSION_DAMAGE_FIELD( 3, 7, 1, 0x3fd6cf5eu, 0x3d8bee81u, 0xbdae2908u),
    SESSION_DAMAGE_FIELD( 6, 7, 1, 0x3fa033f0u, 0x3f40e81du, 0x3dab24a6u),
    SESSION_DAMAGE_FIELD( 9, 7, 1, 0x3f9b5f21u, 0xbf39069au, 0x3dc63172u),
    SESSION_DAMAGE_FIELD(12, 7, 1, 0xbffc4b09u, 0x3f3936e0u, 0x3e8d9f4du),
    SESSION_DAMAGE_FIELD(15, 7, 1, 0xbff4bf41u, 0xbf39b064u, 0x3e48b0a9u),
    SESSION_DAMAGE_FIELD(18, 7, 1, 0x3fa5aa37u, 0x3b2321d8u, 0x3ec43413u),
    SESSION_DAMAGE_FIELD(21, 7, 0, 0, 0, 0),
    SESSION_DAMAGE_FIELD(24, 7, 0, 0, 0, 0),
    SESSION_DAMAGE_FIELD(27, 7, 0, 0, 0, 0),
    SESSION_DAMAGE_FIELD(30, 3, 0, 0, 0, 0),
};
static_assert(sizeof(session_packet_fields_006f56b8) == 11 * sizeof(SessionDamageField));

#undef SESSION_DAMAGE_FIELD
#undef SESSION_PACKET_WORD

const float session_packet_third_006f49d0 = 1.0F / 3.0F;
const float session_packet_sixty_third_006f5834 = 1.0F / 63.0F;
const float session_packet_two_006ea4a0 = 2.0F;

// Native results stay in x87 ST(0), without a FLOAT or DOUBLE return store.
#pragma warning(push)
#pragma warning(disable: 4035)

// NR2003.exe 005486A0, 154 bytes.
float __cdecl session_packet_value_005486a0(void* packet, std::uint32_t index) {
    const auto* descriptor = reinterpret_cast<const std::uint8_t*>(reinterpret_cast<std::uintptr_t>(session_packet_fields_006f56b8)
        + index * sizeof(SessionDamageField));
    const auto special = *reinterpret_cast<const volatile std::uint8_t*>(descriptor + offsetof(SessionDamageField, special));
    auto* source = static_cast<std::uint8_t*>(*reinterpret_cast<void* volatile*>(&packet));
    const auto packed = server_packet_field<std::uint32_t>(source, 8);
    const auto shift = *reinterpret_cast<const volatile std::uint32_t*>(descriptor + offsetof(SessionDamageField, shift));
    const auto mask = *reinterpret_cast<const volatile std::uint32_t*>(descriptor + offsetof(SessionDamageField, mask));
    const auto value = (packed >> (shift & 31u)) & mask;
    if (special != 0 && value == mask) {
        __asm fld session_packet_two_006ea4a0
    } else {
        const std::int64_t numerator = value;
        const auto divisor = static_cast<std::int32_t>(mask - (special != 0 ? 1u : 0u));
        __asm {
            fild numerator
            fidiv divisor
        }
    }
}

// NR2003.exe 00548C50, 57 bytes.
float __cdecl session_packet_value_00548c50(void* packet, std::uint32_t index) {
    const auto packed = server_packet_field<std::uint32_t>(static_cast<std::uint8_t*>(packet), 4);
    const std::int64_t value = (((packed >> 7) & 0xFFu) >> ((index * 2u) & 31u)) & 3u;
    __asm {
        fild value
        fmul session_packet_third_006f49d0
    }
}

// NR2003.exe 00548910, 32 bytes.
float __cdecl session_packet_value_00548910(void* packet) {
    const std::int32_t value = server_packet_field<std::uint16_t>(static_cast<std::uint8_t*>(packet), 0) >> 14;
    __asm {
        fild value
        fmul session_packet_third_006f49d0
    }
}

// NR2003.exe 00548960, 29 bytes.
float __cdecl session_packet_value_00548960(void* packet) {
    const std::int32_t value = (server_packet_field<std::uint16_t>(static_cast<std::uint8_t*>(packet), 2) >> 12) & 3;
    __asm {
        fild value
        fmul session_packet_third_006f49d0
    }
}

// NR2003.exe 005487F0, 33 bytes.
float __cdecl session_packet_value_005487f0(void* packet) {
    const std::int32_t value = server_packet_field<std::uint16_t>(static_cast<std::uint8_t*>(packet), 2) >> 14;
    __asm {
        fild value
        fmul session_packet_third_006f49d0
    }
}

// NR2003.exe 00548360, 39 bytes.
float __cdecl session_packet_value_00548360(void* packet) {
    const std::int64_t value = server_packet_field<std::uint32_t>(static_cast<std::uint8_t*>(packet), 12) & 0x3Fu;
    __asm {
        fild value
        fmul session_packet_sixty_third_006f5834
    }
}

// NR2003.exe 005488B0, 42 bytes.
float __cdecl session_packet_value_005488b0(void* packet) {
    const std::int64_t value = (server_packet_field<std::uint32_t>(static_cast<std::uint8_t*>(packet), 12) >> 6) & 3u;
    __asm {
        fild value
        fmul session_packet_third_006f49d0
    }
}

// NR2003.exe 00548850, 42 bytes.
float __cdecl session_packet_value_00548850(void* packet) {
    const std::int64_t value = (server_packet_field<std::uint32_t>(static_cast<std::uint8_t*>(packet), 12) >> 8) & 3u;
    __asm {
        fild value
        fmul session_packet_third_006f49d0
    }
}
#pragma warning(pop)
}
