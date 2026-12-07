#include "../platform/ptr32.h"
#include "damage_classification.h"
#include "../core/game_server_session_transition.h"

namespace nr::physics {

// Main 00548420..0054842D, 14 bytes. Read the complete damage word once.
__declspec(noinline) unsigned __cdecl damage_flag_00548420(const void* damage) {
    const auto* bytes = static_cast<const unsigned char*>(damage);
    const auto flags = *reinterpret_cast<const volatile unsigned*>(bytes + 0x0C);
    return (flags >> 28) & 1u;
}

// Main 0054B9B0..0054B9EA, 59 bytes. The byte shift truncates before the word store.
void* __fastcall set_damage_suspension_state_0054b9b0(void* damage, void*, std::uint32_t index, std::uint32_t state) {
    const auto slot = *reinterpret_cast<const volatile std::uint32_t*>(&index);
    const auto value = *reinterpret_cast<const volatile std::uint8_t*>(&state);
    const auto shift = (slot * 2u) & 31u;
    const auto mask = (~(3u << shift) << 6) | 0xC03Fu;
    const auto bits = ((static_cast<std::uint32_t>(value) << shift) & 0xFFu) << 6;
    auto* flags = static_cast<volatile std::uint16_t*>(damage);
    const auto previous = *flags;
    *flags = static_cast<std::uint16_t>((previous & mask) | bits);
    return damage;
}

// Main 0054BA50..0054BA8D, 62 bytes. Keep the first store even for a nonzero byte.
std::uint32_t __fastcall set_damage_boolean_0054ba50(void* damage, void*, std::uint32_t index, std::uint32_t state) {
    const auto slot = *reinterpret_cast<const volatile std::uint32_t*>(&index);
    const auto mask = 1u << (slot & 31u);
    const auto value = *reinterpret_cast<const volatile std::uint8_t*>(&state);
    auto* flags = reinterpret_cast<volatile std::uint32_t*>(static_cast<unsigned char*>(damage) + 0x0C);
    const auto previous = *flags;
    const auto cleared = previous & ((~mask << 29) | 0x9FFFFFFFu);
    *flags = cleared;
    if (value == 0) return mask;
    const auto result = cleared | ((mask & 3u) << 29);
    *flags = result;
    return result;
}

// Main 0054B7D0..0054B7F2, 35 bytes. The original EAX result is the previous packed word.
std::uint32_t __fastcall set_damage_component_enabled_0054b7d0(void* damage, void*, std::uint32_t enabled) {
    auto* flags = reinterpret_cast<volatile std::uint32_t*>(static_cast<unsigned char*>(damage) + 0x0C);
    const auto previous = *flags;
    const auto value = *reinterpret_cast<const volatile std::uint8_t*>(&enabled);
    const auto bit = static_cast<std::uint32_t>(value != 0) << 24;
    *flags = ((bit ^ previous) & 0x01000000u) ^ previous;
    return previous;
}

// Main 00548760..0054878E, 47 bytes. Preserve the interleaved source reads and output stores.
std::uint32_t __cdecl read_damage_descriptor_vector_00548760(void* output, std::uint32_t index) {
    const auto slot = *reinterpret_cast<const volatile std::uint32_t*>(&index);
    const auto source = nr::platform::ptr_to_u32(nr2003::core::session_packet_fields_006f56b8) + slot * 21u + 9u;
    auto* destination = *reinterpret_cast<void* const volatile*>(&output);
    auto* words = static_cast<volatile std::uint32_t*>(destination);
    words[0] = *reinterpret_cast<const volatile std::uint32_t*>(source);
    words[1] = *reinterpret_cast<const volatile std::uint32_t*>(source + 4u);
    const auto last = *reinterpret_cast<const volatile std::uint32_t*>(source + 8u);
    words[2] = last;
    return last;
}

// Main 00548740..00548754, 21 bytes. Keep the native index residue above AL.
std::uint32_t __cdecl damage_descriptor_special_00548740(std::uint32_t index) {
    const auto slot = *reinterpret_cast<const volatile std::uint32_t*>(&index);
    const auto descriptor = nr::platform::ptr_to_u32(nr2003::core::session_packet_fields_006f56b8) + slot * 21u;
    const auto special = *reinterpret_cast<const volatile std::uint8_t*>(descriptor + 8u);
    return ((slot * 7u) & 0xFFFFFF00u) | special;
}

// Main 0054B940..0054B969, 42 bytes. The first store can change the later input byte.
void* __fastcall set_damage_flag_byte_0054b940(void* damage, void*, std::uint32_t index, std::uint32_t enabled) {
    const auto slot = *reinterpret_cast<const volatile std::uint32_t*>(&index);
    auto* flags = static_cast<volatile std::uint8_t*>(damage) + 0x0E;
    const auto previous = *flags;
    const auto mask = static_cast<std::uint8_t>(1u << (slot & 31u));
    const auto cleared = static_cast<std::uint8_t>(previous & ~mask);
    *flags = cleared;
    const auto value = *reinterpret_cast<const volatile std::uint8_t*>(&enabled);
    if (value != 0) *flags = static_cast<std::uint8_t>(cleared | mask);
    return damage;
}

}

