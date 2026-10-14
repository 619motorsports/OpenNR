#include "crt_error_text.h"

namespace nr2003::core {

__declspec(naked) std::uint32_t __cdecl crt_strlen_006cbb00(const char*) {
    __asm {
        mov ecx, dword ptr [esp + 0x4]
        test ecx, 0x3
        je short loc_6cbb20
    loc_6cbb0c:
        mov al, byte ptr [ecx]
        inc ecx
        test al, al
        je short loc_6cbb53
        test ecx, 0x3
        jne short loc_6cbb0c
        // Preserve the original full-width alignment instruction.
        _emit 0x05
        _emit 0
        _emit 0
        _emit 0
        _emit 0
    loc_6cbb20:
        mov eax, dword ptr [ecx]
        mov edx, 0x7efefeff
        add edx, eax
        xor eax, -0x1
        xor eax, edx
        add ecx, 0x4
        test eax, 0x81010100
        je short loc_6cbb20
        mov eax, dword ptr [ecx - 0x4]
        test al, al
        je short loc_6cbb71
        test ah, ah
        je short loc_6cbb67
        test eax, 0xff0000
        je short loc_6cbb5d
        test eax, 0xff000000
        je short loc_6cbb53
        jmp short loc_6cbb20
    loc_6cbb53:
        lea eax, [ecx - 0x1]
        mov ecx, dword ptr [esp + 0x4]
        sub eax, ecx
        ret
    loc_6cbb5d:
        lea eax, [ecx - 0x2]
        mov ecx, dword ptr [esp + 0x4]
        sub eax, ecx
        ret
    loc_6cbb67:
        lea eax, [ecx - 0x3]
        mov ecx, dword ptr [esp + 0x4]
        sub eax, ecx
        ret
    loc_6cbb71:
        lea eax, [ecx - 0x4]
        mov ecx, dword ptr [esp + 0x4]
        sub eax, ecx
        ret
    }
}

}
