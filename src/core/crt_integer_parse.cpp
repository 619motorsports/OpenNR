#include "crt_integer_parse.h"
#include "network/crt_thread.h"

namespace nr2003::core {

__declspec(naked) std::uint32_t __cdecl crt_parse_integer_006c7042(const char*, char**, std::int32_t, std::uint32_t) {
    __asm {
        push ebp
        mov ebp, esp
        sub esp, 0xc
        push ebx
        and dword ptr [ebp - 0x8], 0x0
        push esi
        push edi
        mov edi, dword ptr [ebp + 0x8]
        mov bl, byte ptr [edi]
        lea esi, [edi + 0x1]
        mov dword ptr [ebp - 0x4], esi
    loc_6c705a:
        cmp dword ptr [multibyte_width_0075d45c], 0x1
        jle short loc_6c7072
        movzx eax, bl
        push 0x8
        push eax
        call classify_character_006cbb7b
        pop ecx
        pop ecx
        jmp short loc_6c7081
    loc_6c7072:
        mov ecx, dword ptr [ctype_table_0075d250]
        movzx eax, bl
        mov al, byte ptr [ecx + 2*eax]
        and eax, 0x8
    loc_6c7081:
        test eax, eax
        je short loc_6c708a
        mov bl, byte ptr [esi]
        inc esi
        jmp short loc_6c705a
    loc_6c708a:
        cmp bl, 0x2d
        mov dword ptr [ebp - 0x4], esi
        jne short loc_6c7098
        or dword ptr [ebp + 0x14], 0x2
        jmp short loc_6c709d
    loc_6c7098:
        cmp bl, 0x2b
        jne short loc_6c70a3
    loc_6c709d:
        mov bl, byte ptr [esi]
        inc esi
        mov dword ptr [ebp - 0x4], esi
    loc_6c70a3:
        mov eax, dword ptr [ebp + 0x10]
        test eax, eax
        jl loc_6c7237
        cmp eax, 0x1
        je loc_6c7237
        cmp eax, 0x24
        jg loc_6c7237
        push 0x10
        test eax, eax
        pop ecx
        jne short loc_6c70eb
        cmp bl, 0x30
        je short loc_6c70d5
        mov dword ptr [ebp + 0x10], 0xa
        jmp short loc_6c7107
    loc_6c70d5:
        mov al, byte ptr [esi]
        cmp al, 0x78
        je short loc_6c70e8
        cmp al, 0x58
        je short loc_6c70e8
        mov dword ptr [ebp + 0x10], 0x8
        jmp short loc_6c7107
    loc_6c70e8:
        mov dword ptr [ebp + 0x10], ecx
    loc_6c70eb:
        cmp dword ptr [ebp + 0x10], ecx
        jne short loc_6c7107
        cmp bl, 0x30
        jne short loc_6c7107
        mov al, byte ptr [esi]
        cmp al, 0x78
        je short loc_6c70ff
        cmp al, 0x58
        jne short loc_6c7107
    loc_6c70ff:
        mov bl, byte ptr [esi + 0x1]
        inc esi
        inc esi
        mov dword ptr [ebp - 0x4], esi
    loc_6c7107:
        or eax, -0x1
        xor edx, edx
        div dword ptr [ebp + 0x10]
        mov edi, 0x103
        mov dword ptr [ebp - 0xc], eax
    loc_6c7117:
        cmp dword ptr [multibyte_width_0075d45c], 0x1
        movzx esi, bl
        jle short loc_6c712f
        push 0x4
        push esi
        call classify_character_006cbb7b
        pop ecx
        pop ecx
        jmp short loc_6c713a
    loc_6c712f:
        mov eax, dword ptr [ctype_table_0075d250]
        mov al, byte ptr [eax + 2*esi]
        and eax, 0x4
    loc_6c713a:
        test eax, eax
        je short loc_6c7146
        movsx ecx, bl
        sub ecx, 0x30
        jmp short loc_6c7178
    loc_6c7146:
        cmp dword ptr [multibyte_width_0075d45c], 0x1
        jle short loc_6c715a
        push edi
        push esi
        call classify_character_006cbb7b
        pop ecx
        pop ecx
        jmp short loc_6c7165
    loc_6c715a:
        mov eax, dword ptr [ctype_table_0075d250]
        mov ax, word ptr [eax + 2*esi]
        and eax, edi
    loc_6c7165:
        test eax, eax
        je short loc_6c71b3
        movsx eax, bl
        push eax
        call upper_char_006c6c02
        pop ecx
        mov ecx, eax
        sub ecx, 0x37
    loc_6c7178:
        cmp ecx, dword ptr [ebp + 0x10]
        jae short loc_6c71b3
        mov esi, dword ptr [ebp - 0x8]
        or dword ptr [ebp + 0x14], 0x8
        cmp esi, dword ptr [ebp - 0xc]
        jb short loc_6c719d
        jne short loc_6c7197
        or eax, -0x1
        xor edx, edx
        div dword ptr [ebp + 0x10]
        cmp ecx, edx
        jbe short loc_6c719d
    loc_6c7197:
        or dword ptr [ebp + 0x14], 0x4
        jmp short loc_6c71a6
    loc_6c719d:
        imul esi, dword ptr [ebp + 0x10]
        add esi, ecx
        mov dword ptr [ebp - 0x8], esi
    loc_6c71a6:
        mov eax, dword ptr [ebp - 0x4]
        inc dword ptr [ebp - 0x4]
        mov bl, byte ptr [eax]
        jmp loc_6c7117
    loc_6c71b3:
        mov eax, dword ptr [ebp + 0x14]
        dec dword ptr [ebp - 0x4]
        mov ebx, dword ptr [ebp + 0xc]
        test al, 0x8
        jne short loc_6c71d0
        test ebx, ebx
        je short loc_6c71ca
        mov eax, dword ptr [ebp + 0x8]
        mov dword ptr [ebp - 0x4], eax
    loc_6c71ca:
        and dword ptr [ebp - 0x8], 0x0
        jmp short loc_6c721b
    loc_6c71d0:
        test al, 0x4
        mov esi, 0x7fffffff
        jne short loc_6c71f4
        test al, 0x1
        jne short loc_6c721b
        and eax, 0x2
        je short loc_6c71eb
        cmp dword ptr [ebp - 0x8], 0x80000000
        ja short loc_6c71f4
    loc_6c71eb:
        test eax, eax
        jne short loc_6c721b
        cmp dword ptr [ebp - 0x8], esi
        jbe short loc_6c721b
    loc_6c71f4:
        call thread_errno_006d0586
        test byte ptr [ebp + 0x14], 0x1
        mov dword ptr [eax], 0x22
        je short loc_6c720b
        or dword ptr [ebp - 0x8], -0x1
        jmp short loc_6c721b
    loc_6c720b:
        mov eax, dword ptr [ebp + 0x14]
        and al, 0x2
        neg al
        sbb eax, eax
        neg eax
        add eax, esi
        mov dword ptr [ebp - 0x8], eax
    loc_6c721b:
        test ebx, ebx
        je short loc_6c7224
        mov eax, dword ptr [ebp - 0x4]
        mov dword ptr [ebx], eax
    loc_6c7224:
        test byte ptr [ebp + 0x14], 0x2
        je short loc_6c7232
        mov eax, dword ptr [ebp - 0x8]
        neg eax
        mov dword ptr [ebp - 0x8], eax
    loc_6c7232:
        mov eax, dword ptr [ebp - 0x8]
        jmp short loc_6c7242
    loc_6c7237:
        mov eax, dword ptr [ebp + 0xc]
        test eax, eax
        je short loc_6c7240
        mov dword ptr [eax], edi
    loc_6c7240:
        xor eax, eax
    loc_6c7242:
        pop edi
        pop esi
        pop ebx
        leave
        ret
    }
}

}
