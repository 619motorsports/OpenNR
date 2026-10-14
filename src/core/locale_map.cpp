#include "locale_native.h"

namespace nr2003::core {

// NR2003.exe 0x006D02C4, including the original embedded SEH entries.
__declspec(naked) std::int32_t __cdecl locale_map_006d02c4(std::uint32_t, std::uint32_t, const char*, std::int32_t, void*, std::int32_t, std::uint32_t, std::int32_t) {
    __asm {
        push ebp
        mov ebp, esp
        push -0x1
        push OFFSET locale_map_scopes_006fffd8
        push OFFSET crt_seh_handler_006ca5d0
        mov eax, dword ptr fs:[0x0]
        push eax
        mov dword ptr fs:[0x0], esp
        sub esp, 0x1c
        push ebx
        push esi
        push edi
        mov dword ptr [ebp - 0x18], esp
        xor edi, edi
        cmp dword ptr [locale_map_api_00f9f3c0], edi
        jne locale_006d033a
        push edi
        push edi
        push 0x1
        pop ebx
        push ebx
        push OFFSET locale_empty_wide_006fffd4
        mov esi, 0x100
        push esi
        push edi
        call dword ptr [LCMapStringW]
        test eax, eax
        je locale_006d0318
        mov dword ptr [locale_map_api_00f9f3c0], ebx
        jmp locale_006d033a
    locale_006d0318:
        push edi
        push edi
        push ebx
        push OFFSET locale_empty_006fffd0
        push esi
        push edi
        call dword ptr [LCMapStringA]
        test eax, eax
        je locale_006d0452
        mov dword ptr [locale_map_api_00f9f3c0], 0x2
    locale_006d033a:
        cmp dword ptr [ebp + 0x14], edi
        jle locale_006d034f
        push dword ptr [ebp + 0x14]
        push dword ptr [ebp + 0x10]
        call locale_text_length_006d04e8
        pop ecx
        pop ecx
        mov dword ptr [ebp + 0x14], eax
    locale_006d034f:
        mov eax, dword ptr [locale_map_api_00f9f3c0]
        cmp eax, 0x2
        jne locale_006d0376
        push dword ptr [ebp + 0x1c]
        push dword ptr [ebp + 0x18]
        push dword ptr [ebp + 0x14]
        push dword ptr [ebp + 0x10]
        push dword ptr [ebp + 0xc]
        push dword ptr [ebp + 0x8]
        call dword ptr [LCMapStringA]
        jmp locale_006d0454
    locale_006d0376:
        cmp eax, 0x1
        jne locale_006d0452
        cmp dword ptr [ebp + 0x20], edi
        jne locale_006d038c
        mov eax, dword ptr [locale_codepage_00f9f3b8]
        mov dword ptr [ebp + 0x20], eax
    locale_006d038c:
        push edi
        push edi
        push dword ptr [ebp + 0x14]
        push dword ptr [ebp + 0x10]
        mov eax, dword ptr [ebp + 0x24]
        neg eax
        sbb eax, eax
        and eax, 0x8
        inc eax
        push eax
        push dword ptr [ebp + 0x20]
        call dword ptr [MultiByteToWideChar]
        mov ebx, eax
        mov dword ptr [ebp - 0x1c], ebx
        cmp ebx, edi
        je locale_006d0452
        mov dword ptr [ebp - 0x4], edi
        lea eax, [ebx + ebx]
        add eax, 0x3
        and al, -0x4
        call crt_stack_probe_006c5af0
        mov dword ptr [ebp - 0x18], esp
        mov eax, esp
        mov dword ptr [ebp - 0x24], eax
        or dword ptr [ebp - 0x4], -0x1
        jmp locale_006d03e7
    locale_006d03d4:
        push 0x1
        pop eax
        ret
    locale_006d03d8:
        mov esp, dword ptr [ebp - 0x18]
        xor edi, edi
        mov dword ptr [ebp - 0x24], edi
        or dword ptr [ebp - 0x4], -0x1
        mov ebx, dword ptr [ebp - 0x1c]
    locale_006d03e7:
        cmp dword ptr [ebp - 0x24], edi
        je locale_006d0452
        push ebx
        push dword ptr [ebp - 0x24]
        push dword ptr [ebp + 0x14]
        push dword ptr [ebp + 0x10]
        push 0x1
        push dword ptr [ebp + 0x20]
        call dword ptr [MultiByteToWideChar]
        test eax, eax
        je locale_006d0452
        push edi
        push edi
        push ebx
        push dword ptr [ebp - 0x24]
        push dword ptr [ebp + 0xc]
        push dword ptr [ebp + 0x8]
        call dword ptr [LCMapStringW]
        mov esi, eax
        mov dword ptr [ebp - 0x28], esi
        cmp esi, edi
        je locale_006d0452
        test byte ptr [ebp + 0xd], 0x4
        je locale_006d0466
        cmp dword ptr [ebp + 0x1c], edi
        je locale_006d04e1
        cmp esi, dword ptr [ebp + 0x1c]
        jg locale_006d0452
        push dword ptr [ebp + 0x1c]
        push dword ptr [ebp + 0x18]
        push ebx
        push dword ptr [ebp - 0x24]
        push dword ptr [ebp + 0xc]
        push dword ptr [ebp + 0x8]
        call dword ptr [LCMapStringW]
        test eax, eax
        jne locale_006d04e1
    locale_006d0452:
        xor eax, eax
    locale_006d0454:
        lea esp, [ebp - 0x38]
        mov ecx, dword ptr [ebp - 0x10]
        mov dword ptr fs:[0x0], ecx
        pop edi
        pop esi
        pop ebx
        leave
        ret
    locale_006d0466:
        mov dword ptr [ebp - 0x4], 0x1
        lea eax, [esi + esi]
        add eax, 0x3
        and al, -0x4
        call crt_stack_probe_006c5af0
        mov dword ptr [ebp - 0x18], esp
        mov ebx, esp
        mov dword ptr [ebp - 0x20], ebx
        or dword ptr [ebp - 0x4], -0x1
        jmp locale_006d049a
    locale_006d0488:
        push 0x1
        pop eax
        ret
    locale_006d048c:
        mov esp, dword ptr [ebp - 0x18]
        xor edi, edi
        xor ebx, ebx
        or dword ptr [ebp - 0x4], -0x1
        mov esi, dword ptr [ebp - 0x28]
    locale_006d049a:
        cmp ebx, edi
        je locale_006d0452
        push esi
        push ebx
        push dword ptr [ebp - 0x1c]
        push dword ptr [ebp - 0x24]
        push dword ptr [ebp + 0xc]
        push dword ptr [ebp + 0x8]
        call dword ptr [LCMapStringW]
        test eax, eax
        je locale_006d0452
        cmp dword ptr [ebp + 0x1c], edi
        push edi
        push edi
        jne locale_006d04c1
        push edi
        push edi
        jmp locale_006d04c7
    locale_006d04c1:
        push dword ptr [ebp + 0x1c]
        push dword ptr [ebp + 0x18]
    locale_006d04c7:
        push esi
        push ebx
        push 0x220
        push dword ptr [ebp + 0x20]
        call dword ptr [WideCharToMultiByte]
        mov esi, eax
        cmp esi, edi
        je locale_006d0452
    locale_006d04e1:
        mov eax, esi
        jmp locale_006d0454
    }
}

}

