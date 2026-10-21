#include "menu_voice_lifecycle.h"
#include "audio_device_lifetime.h"
#include "audio_buffer_layout.h"

namespace nr2003::menus {
using pump_detail::field;
namespace {
__declspec(noinline) void* __fastcall construct_voice_body(void* voice, volatile std::uint32_t* arguments) {
    struct Capture {
        std::uint32_t a8, a2, a9, a6, a4, a3, gain;
        std::uint8_t a10, a7;
        void* source; void* child;
    }; volatile Capture saved;
    saved.a8 = arguments[7];
    saved.a2 = arguments[1];
    saved.a9 = arguments[8];
    field<std::uint32_t>(voice, 0xc) = saved.a8;
    saved.a6 = arguments[5];
    field<std::uint32_t>(voice, 0x10) = saved.a9;
    saved.a4 = arguments[3];
    field<std::uint32_t>(voice, 0x14) = saved.a2;
    saved.a3 = arguments[2];
    field<std::uint32_t>(voice, 0x24) = saved.a6;
    field<std::uint32_t>(voice, 0x48) = saved.a4;
    saved.a10 = *reinterpret_cast<volatile std::uint8_t*>(arguments + 9);
    field<std::uint32_t>(voice, 0x4c) = saved.a3;
    saved.gain = arguments[4];
    field<std::uint32_t>(voice, 0x28) = 0x3f800000;
    field<std::uint32_t>(voice, 0x30) = 0x3f800000;
    field<std::uint32_t>(voice, 0x3c) = 0x3f800000;
    saved.a7 = *reinterpret_cast<volatile std::uint8_t*>(arguments + 6);
    field<std::uint8_t>(voice, 0x155) = saved.a10;
    // The gain occupies its real pending word before these stores.
    __asm {
        mov esi, voice
        mov edx, saved.gain
        mov al, saved.a7
        xor ebx, ebx
        push edx
        mov ecx, esi
        mov [esi+4], ebx
        mov [esi+8], ebx
        mov [esi+18h], ebx
        mov [esi+1Ch], ebx
        mov [esi+2Ch], ebx
        mov [esi+34h], ebx
        mov [esi+38h], ebx
        mov [esi+50h], bl
        mov [esi+51h], bl
        mov [esi+14Eh], ebx
        mov [esi+152h], bl
        mov [esi+153h], al
        mov [esi+154h], bl
        mov [esi+156h], bl
        mov [esi+157h], ebx
        mov dword ptr [esi], offset menu_voice_table_006f3a30
        call set_menu_voice_gain_004f0790
    }
    saved.source = reinterpret_cast<void*>(arguments[0]);
    if (!saved.source) return voice;
    __asm {
        mov ecx, saved.source
        mov eax, [ecx]
        call dword ptr [eax+4]
        mov saved.child, eax
    }
    field<void*>(voice, 8) = saved.child;
    if (!saved.child) return voice;
    __asm {
        mov ecx, saved.child
        mov edx, [ecx]
        call dword ptr [edx+14h]
        mov ecx, saved.child
        mov eax, [ecx]
        call dword ptr [eax+8]
        mov edx, arguments
        mov [edx+18h], eax
        cmp eax, -1
        jne duration_value
        fld dword ptr [audio_voice_duration_sentinel_006f3a2c]
        jmp store_duration
    duration_value:
        fild dword ptr [edx+18h]
        fmul dword ptr [audio_relative_rate_scale_006f39f0]
    store_duration:
        mov esi, voice
        fstp dword ptr [esi+18h]
    }
    return voice;
}

__declspec(noinline) void** __fastcall create_holder_body(void** holder, volatile std::uint32_t* arguments) {
    struct Capture { std::uint32_t source, group, old_reference; void* voice; }; volatile Capture saved;
    saved.source = arguments[0];
    *static_cast<void* volatile*>(holder) = nullptr;
    if (!saved.source) return holder;
    saved.voice = allocate_menu_voice_004f0710(347);
    if (!saved.voice) return holder;
    // Retain the original load/push order and the captured registration group.
    __asm {
        mov esi, arguments
        mov ecx, [esi+24h]
        mov edx, [esi+20h]
        push ecx
        mov ecx, [esi+1Ch]
        mov ebx, [esi+8]
        mov saved.group, ebx
        push edx
        mov edx, [esi+18h]
        push ecx
        mov ecx, [esi+14h]
        push edx
        mov edx, [esi+10h]
        push ecx
        mov ecx, [esi+0Ch]
        push edx
        mov edx, [esi+4]
        push ecx
        push ebx
        push edx
        push saved.source
        mov ecx, saved.voice
        call construct_menu_voice_004f05f0
        mov saved.voice, eax
    }
    if (!saved.voice) return holder;
    saved.old_reference = field<std::uint32_t>(saved.voice, 4);
    *static_cast<void* volatile*>(holder) = saved.voice;
    field<std::uint32_t>(saved.voice, 4) = saved.old_reference + 1;
    field<std::uint32_t>(saved.voice, 4) = saved.old_reference + 2;
    field<std::uint32_t>(saved.voice, 4) = saved.old_reference + 1;
    if (saved.old_reference + 1 == 0) {
        __asm {
            mov ecx, saved.voice
            mov eax, [ecx]
            push 1
            call dword ptr [eax]
        }
    }
    register_audio_voice_004eeb20(holder, saved.group);
    return holder;
}
}

// Public arguments remain in the caller's original ten-word packet.
__declspec(naked) void* __fastcall construct_menu_voice_004f05f0(void*, void*,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    __asm { lea edx, [esp+4] }
    __asm { call construct_voice_body }
    __asm { ret 28h }
}
__declspec(naked) void** __fastcall create_menu_voice_holder_004ed0d0(void**, void*,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    __asm { lea edx, [esp+4] }
    __asm { call create_holder_body }
    __asm { ret 28h }
}
}
