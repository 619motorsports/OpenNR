#include "track_surface_population.h"
#include "track_fields.h"

namespace nr::physics {
using nr2003::core::seed_random_005f5650;
using nr2003::core::random_integer_005f5670;
using nr2003::core::random_normal_005f56e0;

// NR2003.exe 0x00510100, complete original body.
__declspec(naked) void __cdecl build_surface_sample_values_00510100(void*, const void*, float, float, std::int32_t) {
    __asm {
        MOV EAX,dword ptr [ESP + 0x8]
        PUSH ESI
        MOV ESI,dword ptr [ESP + 0x8]
        FLD dword ptr [EAX + 0x10]
        FMUL dword ptr [surface_milli_006ea67c]
        FSTP dword ptr [surface_amplitudes_00bad900]
        FLD dword ptr [EAX + 0x14]
        FMUL dword ptr [surface_milli_006ea67c]
        FSTP dword ptr [surface_amplitudes_00bad900 + 0x4]
        FLD dword ptr [EAX + 0x18]
        FMUL dword ptr [surface_milli_006ea67c]
        FSTP dword ptr [surface_amplitudes_00bad900 + 0x8]
        FLD dword ptr [EAX + 0x1c]
        FMUL dword ptr [surface_milli_006ea67c]
        FSTP dword ptr [surface_amplitudes_00bad900 + 0xc]
        MOV ECX,dword ptr [EAX + 0x20]
        MOV dword ptr [surface_lengths_00ba71c4],ECX
        MOV EDX,dword ptr [EAX + 0x24]
        MOV dword ptr [surface_lengths_00ba71c4 + 0x4],EDX
        MOV ECX,dword ptr [EAX + 0x28]
        MOV dword ptr [surface_lengths_00ba71c4 + 0x8],ECX
        MOV EDX,dword ptr [EAX + 0x2c]
        MOV EAX,dword ptr [ESP + 0x14]
        MOV ECX,dword ptr [ESP + 0x10]
        PUSH EAX
        PUSH ECX
        PUSH 0x0
        PUSH 0x0
        PUSH 0x0
        PUSH 0x0
        PUSH ESI
        MOV dword ptr [surface_lengths_00ba71c4 + 0xc],EDX
        MOV dword ptr [surface_next_sample_00ba72ec],0x0
        MOV dword ptr [surface_sample_index_00bb3f5c],0x0
        CALL subdivide_surface_samples_005101c0
        MOV EAX,[surface_sample_index_00bb3f5c]
        MOV ECX,dword ptr [ESP + 0x34]
        ADD ESP,0x1c
        CMP EAX,ECX
        JGE L005101bb
    L005101a5:
        MOV dword ptr [ESI + EAX*0x8],0x0
        MOV EAX,[surface_sample_index_00bb3f5c]
        INC EAX
        CMP EAX,ECX
        MOV [surface_sample_index_00bb3f5c],EAX
        JL L005101a5
    L005101bb:
        POP ESI
        RET
    }
}

}
