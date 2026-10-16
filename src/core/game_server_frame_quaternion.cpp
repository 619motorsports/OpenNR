#include "game_server_frame_decode.h"

namespace nr2003::core {
using nr::physics::track_one_006e97d8;

// NR2003.exe 005F5A60, 47 bytes. The matrix writer must inherit these exact incoming words.
__declspec(naked) void* __cdecl write_track_quaternion_005f5a60(void*, const void*) {
    __asm {
        mov ecx, [esp + 8]
        mov eax, [esp + 4]
        add eax, 058h
        mov [esp + 8], ecx
        mov edx, [ecx]
        mov [esp + 4], eax
        mov [eax + 024h], edx
        mov edx, [ecx + 4]
        mov [eax + 028h], edx
        mov edx, [ecx + 8]
        mov [eax + 02ch], edx
        mov edx, [ecx + 0ch]
        mov [eax + 030h], edx
        jmp write_track_quaternion_matrix_005f6e40
    }
}

// NR2003.exe 005F6E40, 209 bytes. The rounded term replaces the second incoming word.
__declspec(noinline) void* __cdecl write_track_quaternion_matrix_005f6e40(void*, const void*) {
    volatile std::uint32_t scratch[5];
    static_assert(sizeof(scratch) == 20);
    volatile std::uint32_t* incoming;
    void* output;
    __asm {
        lea edx, [ebp + 8]
        mov incoming, edx
        mov eax, [edx + 4]
        fld dword ptr [eax + 0ch]
        fadd st(0), st(0)
        fld st(0)
        fmul dword ptr [eax]
        fld st(1)
        fmul dword ptr [eax + 4]
        fld st(2)
        fmul dword ptr [eax + 8]
        fxch st(3)
        fmul dword ptr [eax + 0ch]
        fstp dword ptr [edx + 4]
        fld dword ptr [eax]
        fadd st(0), st(0)
        fld st(0)
        fmul dword ptr [eax + 4]
        fstp dword ptr scratch[0]
        fld st(0)
        fmul dword ptr [eax + 8]
        fstp dword ptr scratch[4]
        fld dword ptr [eax + 4]
        fadd st(0), st(0)
        fld st(0)
        fmul dword ptr [eax + 8]
        fstp dword ptr scratch[8]
        fmul dword ptr [eax + 4]
        fstp dword ptr scratch[12]
        fld dword ptr [eax + 8]
        fld st(0)
        fmul st(0), st(1)
        fadd st(0), st(0)
        fstp dword ptr scratch[16]
        fstp st(0)
        fmul dword ptr [eax]
        mov eax, [edx]
        mov output, eax
        fadd dword ptr [edx + 4]
        fsub dword ptr [track_one_006e97d8]
        fstp dword ptr [eax]
        fld dword ptr scratch[0]
        fsub st(0), st(3)
        fstp dword ptr [eax + 4]
        fld dword ptr scratch[4]
        fadd st(0), st(1)
        fstp dword ptr [eax + 8]
        fld dword ptr scratch[0]
        fadd st(0), st(3)
        fstp dword ptr [eax + 0ch]
        fstp st(2)
        fld dword ptr scratch[12]
        fadd dword ptr [edx + 4]
        fsub dword ptr [track_one_006e97d8]
        fstp dword ptr [eax + 010h]
        fld dword ptr scratch[8]
        fsub st(0), st(1)
        fstp dword ptr [eax + 014h]
        fld dword ptr scratch[4]
        fsub st(0), st(2)
        fstp dword ptr [eax + 018h]
        fstp st(1)
        fld dword ptr scratch[8]
        fadd st(0), st(1)
        fstp dword ptr [eax + 01ch]
        fstp st(0)
        fld dword ptr scratch[16]
        fadd dword ptr [edx + 4]
        fsub dword ptr [track_one_006e97d8]
        fstp dword ptr [eax + 020h]
    }
    return output;
}
}
