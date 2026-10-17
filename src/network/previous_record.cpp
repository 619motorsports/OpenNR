#include "previous_record.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error This native ABI leaf requires MSVC x86 inline assembly.
#endif

#pragma runtime_checks("", off)
#pragma optimize("gty", on)
namespace nr2003::network {
using nr::physics::default_model_word_00b70db0;

// NR2003.exe 00501EE0..00501F11.
__declspec(naked) std::uint32_t __cdecl previous_record_00501ee0(std::uint32_t) {
    __asm {
        mov ecx, dword ptr [esp + 4]
        test ecx, ecx
        jz short previous_zero
        mov ax, word ptr [ecx + 2]
        test ax, ax
        jz short previous_zero
        and eax, 0xffff
        // Keep the subtraction before the base read for native fault state.
        sub ecx, eax
        mov eax, ecx
        mov ecx, dword ptr [default_model_word_00b70db0]
        cmp eax, ecx
        jnc short previous_return
        mov edx, dword ptr [recording_end_address_00b70db8]
        sub edx, ecx
        add eax, edx
        ret
    previous_zero:
        xor eax, eax
    previous_return:
        ret
    }
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
