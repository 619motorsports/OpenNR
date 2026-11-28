#include "menu_voice_lifecycle.h"
#include <intrin.h>
#include "../physics/track_coordinates.h"

namespace nr2003::menus {
using pump_detail::field;
using nr::physics::track_zero_006ea454;
using nr::physics::track_one_006e97d8;

// The x87 status tests also define the raw EAX and NaN behavior.
__declspec(naked) std::uint32_t __fastcall set_menu_voice_gain_004f0790(void*, void*, std::uint32_t) {
    __asm {
        fld dword ptr [esp+4]
        fcomp track_zero_006ea454
        fnstsw ax
        test ah, 5
        jp upper
        mov dword ptr [ecx+20h], 0
        ret 4
    upper:
        fld dword ptr [esp+4]
        fcomp track_one_006e97d8
        fnstsw ax
        and eax, 4100h
        jne copy_value
        mov dword ptr [ecx+20h], 3F800000h
        ret 4
    copy_value:
        mov eax, [esp+4]
        mov [ecx+20h], eax
        ret 4
    }
}

// Main 004F06F0..004F070D captures the child before publishing the derived table.
__declspec(noinline) void __fastcall dispose_menu_voice_004f06f0(void* voice, void*) {
    const auto child = *reinterpret_cast<void* const volatile*>(static_cast<std::uint8_t*>(voice) + 8);
    *reinterpret_cast<void* const* volatile*>(voice) = menu_voice_table_006f3a30;
    if (child != nullptr) {
        const auto table = *reinterpret_cast<const volatile std::uint32_t*>(child);
        const auto destroy = *reinterpret_cast<const volatile std::uint32_t*>(table);
        reinterpret_cast<void(__thiscall*)(void*, std::uint32_t)>(destroy)(child, 1);
    }
    *reinterpret_cast<void* const* volatile*>(voice) = menu_voice_base_table_006f3a34;
}

#pragma runtime_checks("", off)
// Main 004F0AB0..004F0AD2 reads the caller's delete byte after disposal.
__declspec(noinline) void* __fastcall delete_menu_voice_004f0ab0(void* voice, void*, std::uint32_t) {
    dispose_menu_voice_004f06f0(voice, nullptr);
    const auto* flags = reinterpret_cast<const volatile std::uint8_t*>(_AddressOfReturnAddress()) + 4;
    if ((*flags & 1u) != 0) recycle_menu_voice_004f0730(voice, 347);
    return voice;
}
// Main 004F0AE0..004F0AFF captures the delete byte before publishing the base table.
__declspec(noinline) void* __fastcall delete_menu_voice_base_004f0ae0(void* voice, void*, std::uint32_t) {
    const auto* flags = reinterpret_cast<const volatile std::uint8_t*>(_AddressOfReturnAddress()) + 4;
    const auto captured = *flags;
    *reinterpret_cast<void* const* volatile*>(voice) = menu_voice_base_table_006f3a34;
    if ((captured & 1u) != 0) mem_free_005cfccc(voice);
    return voice;
}
#pragma runtime_checks("", restore)
}
