#include "crt_descriptor_state.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::core {

__declspec(naked) std::int32_t __cdecl crt_close_descriptor_006d42d5(std::int32_t) {
    __asm {
        push esi
        mov esi, dword ptr [esp + 0x8]
        cmp esi, dword ptr [crt_descriptor_count_00faec80]
        jae crtio_6d431a
        mov ecx, esi
        mov eax, esi
        sar ecx, 0x5
        and eax, 0x1f
        mov ecx, dword ptr [4*ecx + crt_descriptor_blocks_00faeb80]
        lea eax, [eax + 8*eax]
        test byte ptr [ecx + 4*eax + 0x4], 0x1
        je crtio_6d431a
        push edi
        push esi
        call crt_lock_descriptor_006d7d28
        push esi
        call crt_close_descriptor_locked_006d4332
        push esi
        mov edi, eax
        call crt_unlock_descriptor_006d7d87
        add esp, 0xc
        mov eax, edi
        pop edi
        pop esi
        ret
    crtio_6d431a:
        call thread_errno_006d0586
        mov dword ptr [eax], 0x9
        call thread_dos_errno_006d058f
        and dword ptr [eax], 0x0
        or eax, -0x1
        pop esi
        ret
    }
}

__declspec(naked) std::int32_t __cdecl crt_close_descriptor_locked_006d4332(std::int32_t) {
    __asm {
        push esi
        mov esi, dword ptr [esp + 0x8]
        push edi
        push esi
        call crt_descriptor_handle_006d7c3f
        cmp eax, -0x1
        pop ecx
        je crtio_6d4380
        cmp esi, 0x1
        je crtio_6d434e
        cmp esi, 0x2
        jne crtio_6d4364
    crtio_6d434e:
        push 0x2
        call crt_descriptor_handle_006d7c3f
        push 0x1
        mov edi, eax
        call crt_descriptor_handle_006d7c3f
        pop ecx
        cmp eax, edi
        pop ecx
        je crtio_6d4380
    crtio_6d4364:
        push esi
        call crt_descriptor_handle_006d7c3f
        pop ecx
        push eax
        call dword ptr [CloseHandle]
        test eax, eax
        jne crtio_6d4380
        call dword ptr [GetLastError]
        mov edi, eax
        jmp crtio_6d4382
    crtio_6d4380:
        xor edi, edi
    crtio_6d4382:
        push esi
        call crt_clear_descriptor_handle_006d7bc0
        mov eax, esi
        and esi, 0x1f
        sar eax, 0x5
        pop ecx
        mov eax, dword ptr [4*eax + crt_descriptor_blocks_00faeb80]
        lea ecx, [esi + 8*esi]
        and byte ptr [eax + 4*ecx + 0x4], 0x0
        test edi, edi
        je crtio_6d43b0
        push edi
        call map_thread_error_006d0513
        pop ecx
        or eax, -0x1
        jmp crtio_6d43b2
    crtio_6d43b0:
        xor eax, eax
    crtio_6d43b2:
        pop edi
        pop esi
        ret
    }
}

}

