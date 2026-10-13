#include "wave_compressed.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

__declspec(naked) std::int32_t __cdecl close_compressed_callback_004f0d40(CompressedWaveState*) {
    __asm {
        xor eax, eax
        ret
    }
}

__declspec(naked) std::int32_t __cdecl tell_compressed_callback_004f0d50(CompressedWaveState*) {
    __asm {
        mov eax, dword ptr [esp + 04h]
        mov eax, dword ptr [eax + 02e0h]
        ret
    }
}

__declspec(naked) CompressedWaveState* __fastcall initialize_compressed_state_004f0d60(CompressedWaveState*) {
    __asm {
        mov eax, ecx
        xor ecx, ecx
        mov dword ptr [eax], ecx
        mov dword ptr [eax + 02e0h], ecx
        mov dword ptr [eax + 02e4h], ecx
        mov dword ptr [eax + 02e8h], ecx
        mov byte ptr [eax + 02ech], cl
        ret
    }
}

__declspec(naked) void __fastcall dispose_wave_block_004f0f90(WaveBlock*) {
    __asm {
        // The original block disposal contains only RET.
        _emit 0c3h
    }
}

}

