#include "ogl_crt_format.h"

#undef InterlockedIncrement
#undef InterlockedDecrement
extern "C" __declspec(dllimport) LONG WINAPI InterlockedIncrement(volatile LONG*);
extern "C" __declspec(dllimport) LONG WINAPI InterlockedDecrement(volatile LONG*);

namespace nr::graphics {

// rend_ogl.dll 10061D0B, 89 bytes. The decrement provider is captured after increment.
__declspec(noinline) std::int32_t __cdecl ogl_format_wide_character_10061d0b(char*, std::uint32_t) {
    volatile std::uint32_t* packet;
    __asm {
        lea eax, [ebp + 8]
        mov packet, eax
    }
    auto readers = reinterpret_cast<volatile LONG*>(&ogl_locale_readers_1019419c);
    // These native imports must remain indirect calls through their actual IAT cells.
    InterlockedIncrement(readers);
    LONG (WINAPI* decrement)(volatile LONG*);
    __asm {
        mov eax, dword ptr [InterlockedDecrement]
        mov decrement, eax
    }
    bool locked = false;
    if (*reinterpret_cast<volatile std::int32_t*>(&ogl_locale_writers_10194198) != 0) {
        decrement(readers);
        lock_ogl_locale_1005b7e6(19);
        locked = true;
    }
    std::uint32_t converted;
    __asm {
        mov edx, packet
        push dword ptr [edx + 4]
        push dword ptr [edx]
        call ogl_convert_wide_character_10061d64
        pop ecx
        mov converted, eax
    }
    packet[1] = converted;
    __asm { pop ecx }
    if (locked) unlock_ogl_locale_1005b847(19);
    else decrement(readers);
    return static_cast<std::int32_t>(packet[1]);
}

// rend_ogl.dll 10061D64, 105 bytes. The actual output argument becomes used-default scratch.
__declspec(noinline) std::int32_t __cdecl ogl_convert_wide_character_10061d64(char*, std::uint32_t) {
    volatile std::uint32_t* packet;
    __asm {
        lea eax, [ebp + 8]
        mov packet, eax
    }
    auto destination = reinterpret_cast<char*>(packet[0]);
    if (!destination) return 0;
    if (*reinterpret_cast<volatile std::uint32_t*>(&ogl_locale_lcid_1017ab9c) == 0) {
        const auto character = *reinterpret_cast<volatile std::uint16_t*>(packet + 1);
        if (character <= 255) {
            *reinterpret_cast<volatile std::uint8_t*>(destination) = static_cast<std::uint8_t>(character);
            return 1;
        }
    } else {
        packet[0] &= 0;
        std::int32_t result;
        __asm {
            mov edx, packet
            push edx
            push 0
            push dword ptr [ogl_multibyte_width_10072bac]
            push destination
            lea eax, [edx + 4]
            push 1
            push eax
            push 0x220
            push dword ptr [ogl_locale_codepage_1017abac]
            call dword ptr [WideCharToMultiByte]
            mov result, eax
        }
        if (result && packet[0] == 0) return result;
    }
    *static_cast<volatile std::int32_t*>(ogl_error_pointer_100626b5()) = 42;
    return -1;
}

}
