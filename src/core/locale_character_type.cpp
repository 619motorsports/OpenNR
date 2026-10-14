#include "locale_native.h"

namespace nr2003::core {

// NR2003.exe 0x006D67BF, including the original embedded SEH entries.
__declspec(naked) std::int32_t __cdecl locale_character_type_006d67bf(std::uint32_t, const char*, std::int32_t, std::uint16_t*, std::uint32_t, std::uint32_t, std::int32_t) {
    __asm {
        push ebp
        mov ebp, esp
        push -0x1
        push OFFSET locale_type_scopes_00700a58
        push OFFSET crt_seh_handler_006ca5d0
        mov eax, dword ptr fs:[0x0]
        push eax
        mov dword ptr fs:[0x0], esp
        sub esp, 0x18
        push ebx
        push esi
        push edi
        mov dword ptr [ebp - 0x18], esp
        mov eax, dword ptr [locale_type_api_00f9f558]
        xor ebx, ebx
        cmp eax, ebx
        jne locale_006d682e
        lea eax, [ebp - 0x1c]
        push eax
        push 0x1
        pop esi
        push esi
        push OFFSET locale_empty_wide_006fffd4
        push esi
        call dword ptr [GetStringTypeW]
        test eax, eax
        je locale_006d680c
        mov eax, esi
        jmp locale_006d6829
    locale_006d680c:
        lea eax, [ebp - 0x1c]
        push eax
        push esi
        push OFFSET locale_empty_006fffd0
        push esi
        push ebx
        call dword ptr [GetStringTypeA]
        test eax, eax
        je locale_006d68f4
        push 0x2
        pop eax
    locale_006d6829:
        mov dword ptr [locale_type_api_00f9f558], eax
    locale_006d682e:
        cmp eax, 0x2
        jne locale_006d6857
        mov eax, dword ptr [ebp + 0x1c]
        cmp eax, ebx
        jne locale_006d683f
        mov eax, dword ptr [locale_identifier_00f9f3a8]
    locale_006d683f:
        push dword ptr [ebp + 0x14]
        push dword ptr [ebp + 0x10]
        push dword ptr [ebp + 0xc]
        push dword ptr [ebp + 0x8]
        push eax
        call dword ptr [GetStringTypeA]
        jmp locale_006d68f6
    locale_006d6857:
        cmp eax, 0x1
        jne locale_006d68f4
        cmp dword ptr [ebp + 0x18], ebx
        jne locale_006d686d
        mov eax, dword ptr [locale_codepage_00f9f3b8]
        mov dword ptr [ebp + 0x18], eax
    locale_006d686d:
        push ebx
        push ebx
        push dword ptr [ebp + 0x10]
        push dword ptr [ebp + 0xc]
        mov eax, dword ptr [ebp + 0x20]
        neg eax
        sbb eax, eax
        and eax, 0x8
        inc eax
        push eax
        push dword ptr [ebp + 0x18]
        call dword ptr [MultiByteToWideChar]
        mov dword ptr [ebp - 0x20], eax
        cmp eax, ebx
        je locale_006d68f4
        mov dword ptr [ebp - 0x4], ebx
        lea edi, [eax + eax]
        mov eax, edi
        add eax, 0x3
        and al, -0x4
        call crt_stack_probe_006c5af0
        mov dword ptr [ebp - 0x18], esp
        mov esi, esp
        mov dword ptr [ebp - 0x24], esi
        push edi
        push ebx
        push esi
        call crt_fill_006d5d40
        add esp, 0xc
        jmp locale_006d68c3
    locale_006d68b8:
        push 0x1
        pop eax
        ret
    locale_006d68bc:
        mov esp, dword ptr [ebp - 0x18]
        xor ebx, ebx
        xor esi, esi
    locale_006d68c3:
        or dword ptr [ebp - 0x4], -0x1
        cmp esi, ebx
        je locale_006d68f4
        push dword ptr [ebp - 0x20]
        push esi
        push dword ptr [ebp + 0x10]
        push dword ptr [ebp + 0xc]
        push 0x1
        push dword ptr [ebp + 0x18]
        call dword ptr [MultiByteToWideChar]
        cmp eax, ebx
        je locale_006d68f4
        push dword ptr [ebp + 0x14]
        push eax
        push esi
        push dword ptr [ebp + 0x8]
        call dword ptr [GetStringTypeW]
        jmp locale_006d68f6
    locale_006d68f4:
        xor eax, eax
    locale_006d68f6:
        lea esp, [ebp - 0x34]
        mov ecx, dword ptr [ebp - 0x10]
        mov dword ptr fs:[0x0], ecx
        pop edi
        pop esi
        pop ebx
        leave
        ret
    }
}

}

