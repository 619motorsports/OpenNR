#include "menu_voice_lifecycle.h"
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

void __fastcall dispose_menu_voice_004f06f0(void* voice, void*) {
    void* child = field<void*>(voice, 8);
    field<void* const*>(voice, 0) = menu_voice_table_006f3a30;
    if (child) {
        __asm {
            mov ecx, child
            mov eax, [ecx]
            push 1
            call dword ptr [eax]
        }
    }
    field<void* const*>(voice, 0) = menu_voice_base_table_006f3a34;
}

namespace {
__declspec(noinline) void* __fastcall delete_voice_body(void* voice, volatile std::uint32_t* flags) {
    dispose_menu_voice_004f06f0(voice, nullptr);
    if (*reinterpret_cast<volatile std::uint8_t*>(flags) & 1)
        recycle_menu_voice_004f0730(voice, 347);
    return voice;
}
__declspec(noinline) void* __fastcall delete_base_body(void* voice, volatile std::uint32_t* flags) {
    const std::uint8_t captured = *reinterpret_cast<volatile std::uint8_t*>(flags);
    field<void* const*>(voice, 0) = menu_voice_base_table_006f3a34;
    if (captured & 1) mem_free_005cfccc(voice);
    return voice;
}
}

// These adapters pass the actual public flag word, rather than a private copy.
__declspec(naked) void* __fastcall delete_menu_voice_004f0ab0(void*, void*, std::uint32_t) {
    __asm { lea edx, [esp+4] }
    __asm { call delete_voice_body }
    __asm { ret 4 }
}
__declspec(naked) void* __fastcall delete_menu_voice_base_004f0ae0(void*, void*, std::uint32_t) {
    __asm { lea edx, [esp+4] }
    __asm { call delete_base_body }
    __asm { ret 4 }
}
}
