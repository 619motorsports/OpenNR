#include "wave_compressed.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

CompressedWavePool* compressed_wave_pool_00acc8ac = nullptr;

__declspec(naked) CompressedWaveState* __cdecl allocate_compressed_state_004f0d80(std::uint32_t) {
    __asm {
        mov ecx, dword ptr compressed_wave_pool_00acc8ac
        mov eax, [ecx]
        mov edx, [ecx + 4]
        cmp eax, edx
        je compressed_pool_end
        mov edx, [eax]
        mov [ecx], edx
        ret
    compressed_pool_end:
        xor eax, eax
        ret
    }
}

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

