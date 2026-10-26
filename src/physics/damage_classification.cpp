#include "coefficient_table.h"
#include "damage_classification.h"
#include "mechanical_drag.h"
#include "model_damage_totals.h"
#include "../core/game_server_session_transition.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr::physics {

static const double angle_scale = 1.2732395447359333;
static const float one = 1.0f;
static const float minimum_grip = 0.25f;

// NR2003.exe 0x0051f8d0. See docs/physics.md.
__declspec(naked) float __cdecl damage_slip_grip_0051f8d0(void* car) {
    __asm {
        mov eax,dword ptr [esp + 04h]
        mov ecx,03f800000h
        fld dword ptr [eax + 0197eh]
        fmul double ptr angle_scale
        mov edx,dword ptr [eax + 01d1ah]
        mov dword ptr [eax + 01d56h],ecx
        cmp edx,ecx
        fstp dword ptr [esp + 04h]
        fld dword ptr [eax + 01cfah]
        fmul dword ptr [eax + 01a86h]
        jz loc_0051f91b
        fld dword ptr [coefficient_records_0074aa70 + 0298h]
        fmul dword ptr [esp + 04h]
        fadd dword ptr [eax + 01d1ah]
        fstp dword ptr [eax + 01d56h]
    loc_0051f91b:
        cmp dword ptr [eax + 01d1eh],ecx
        jz loc_0051f93f
        fld dword ptr [coefficient_records_0074aa70 + 0298h]
        fmul dword ptr [esp + 04h]
        fsubr dword ptr [eax + 01d1eh]
        fmul dword ptr [eax + 01d56h]
        fstp dword ptr [eax + 01d56h]
    loc_0051f93f:
        cmp dword ptr [eax + 01cfeh],ecx
        jz loc_0051f963
        fld dword ptr [coefficient_records_0074aa70 + 02f8h]
        fmul dword ptr [esp + 04h]
        fadd dword ptr [eax + 01cfeh]
        fmul dword ptr [eax + 01d56h]
        fstp dword ptr [eax + 01d56h]
    loc_0051f963:
        cmp dword ptr [eax + 01d02h],ecx
        jz loc_0051f987
        fld dword ptr [coefficient_records_0074aa70 + 02f8h]
        fmul dword ptr [esp + 04h]
        fsubr dword ptr [eax + 01d02h]
        fmul dword ptr [eax + 01d56h]
        fstp dword ptr [eax + 01d56h]
    loc_0051f987:
        fmul dword ptr [eax + 01d56h]
        fcom dword ptr minimum_grip
        fnstsw ax
        test ah,05h
        jp loc_0051f9a2
        fstp st(0)
        fld dword ptr minimum_grip
    loc_0051f9a2:
        ret
    }
}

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
    const auto source = reinterpret_cast<std::uint32_t>(nr2003::core::session_packet_fields_006f56b8) + slot * 21u + 9u;
    auto* destination = *reinterpret_cast<void* const volatile*>(&output);
    auto* words = static_cast<volatile std::uint32_t*>(destination);
    words[0] = *reinterpret_cast<const volatile std::uint32_t*>(source);
    words[1] = *reinterpret_cast<const volatile std::uint32_t*>(source + 4u);
    const auto last = *reinterpret_cast<const volatile std::uint32_t*>(source + 8u);
    words[2] = last;
    return last;
}

}

