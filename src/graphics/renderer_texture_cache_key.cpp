#include "renderer_texture_cache.h"
#include "core/crt_strings.h"
#include "core/task_thread.h"
#include <intrin.h>

using nr2003::core::compare_n_006c4fe0;
using nr2003::core::copy_n_006c4b00;

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

// NR2003.exe 005E4880..005E48A7. Read the payload home after copying.
__declspec(noinline) void* __fastcall texture_cache_key_005e4880(void* output, void*, const char*, void*) {
    auto* homes = reinterpret_cast<void* volatile*>(_AddressOfReturnAddress()) + 1;
    const auto* source = static_cast<const char*>(homes[0]);
    copy_n_006c4b00(static_cast<char*>(output), source, 0x100);
    auto* payload = homes[1];
    const auto image = *static_cast<void* volatile*>(payload);
    *reinterpret_cast<void* volatile*>(static_cast<std::uint8_t*>(output) + 0x100) = image;
    return output;
}

// NR2003.exe 005E48B0..005E48D9. Keep the captured source through copying.
__declspec(noinline) void* __fastcall copy_texture_cache_key_005e48b0(void* output, void*, const void*) {
    auto* homes = reinterpret_cast<const void* volatile*>(_AddressOfReturnAddress()) + 1;
    const auto* source = static_cast<const std::uint8_t*>(homes[0]);
    copy_n_006c4b00(static_cast<char*>(output), reinterpret_cast<const char*>(source), 0x100);
    auto* image = *reinterpret_cast<void* const volatile*>(source + 0x100);
    *reinterpret_cast<void* volatile*>(static_cast<std::uint8_t*>(output) + 0x100) = image;
    return output;
}

// NR2003.exe 0x005e49e0. See docs/graphics.md.
__declspec(naked) bool __fastcall texture_cache_less_005e49e0(void*, void*, const void*) {
    __asm {
        MOV EAX,dword ptr [ESP + 04h]
        PUSH EBX
        CMP ECX,EAX
        MOV BL,01h
        JZ loc_005e4a04
        PUSH 0100h
        PUSH EAX
        PUSH ECX
        CALL compare_n_006c4fe0
        ADD ESP,0ch
        TEST EAX,EAX
        JL loc_005e4a04
        XOR AL,AL
        POP EBX
        RET 04h
    loc_005e4a04:
        MOV AL,BL
        POP EBX
        RET 04h
    }
}

}

