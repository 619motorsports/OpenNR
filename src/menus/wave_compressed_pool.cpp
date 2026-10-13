#include "wave_voice_methods.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

CompressedWavePool* compressed_wave_pool_00acc8ac = nullptr;

__declspec(naked) void __cdecl free_compressed_state_004f0da0(CompressedWaveState*, std::uint32_t) {
    __asm {
        mov eax, dword ptr compressed_wave_pool_00acc8ac
        mov ecx, dword ptr [esp + 04h]
        mov edx, dword ptr [eax + 04h]
        mov dword ptr [eax + 04h], ecx
        mov dword ptr [edx], ecx
        ret
    }
}

}

