#include "rts_native_scan.h"

namespace nr::physics {

// rts.dll 0x1001b1a6, 101 bytes. Keep the captured descriptor and original pending lock word.
#pragma runtime_checks("", off)
__declspec(naked) std::int32_t __cdecl rts_read_1001b1a6(std::uint32_t descriptor, void* output, std::uint32_t count){
    __asm {
        push esi
        mov esi, dword ptr [esp + 0x8]
        cmp esi, dword ptr [rts_lowio_limit_10059360]
        jae native_1001b1f3
        mov ecx, esi
        mov eax, esi
        sar ecx, 0x5
        and eax, 0x1f
        mov ecx, dword ptr [4*ecx + rts_lowio_pages_10059260]
        lea eax, [eax + 8*eax]
        test byte ptr [ecx + 4*eax + 0x4], 0x1
        je native_1001b1f3
        push edi
        push esi
        call rts_lock_handle_1001fba3
        push dword ptr [esp + 0x18]
        push dword ptr [esp + 0x18]
        push esi
        call rts_read_lk_1001b20b
        push esi
        mov edi, eax
        call rts_unlock_handle_1001fc02
        add esp, 0x14
        mov eax, edi
        pop edi
        pop esi
        ret
    native_1001b1f3:
        call rts_errno
        mov dword ptr [eax], 0x9
        call rts_doserrno
        and dword ptr [eax], 0x0
        or eax, -0x1
        pop esi
        ret
    }
}
#pragma runtime_checks("", restore)

// rts.dll 0x1001b20b, 473 bytes. Publish the original DWORD count and BYTE lookahead homes to ReadFile.
#pragma runtime_checks("", off)
__declspec(naked) std::int32_t __cdecl rts_read_lk_1001b20b(std::uint32_t descriptor, void* output, std::uint32_t count){
    __asm {
        push ebp
        mov ebp, esp
        sub esp, 0xc
        and dword ptr [ebp - 0x8], 0x0
        cmp dword ptr [ebp + 0x10], 0x0
        push ebx
        mov ebx, dword ptr [ebp + 0xc]
        push esi
        push edi
        mov edx, ebx
        je native_1001b3dd
        mov eax, dword ptr [ebp + 0x8]
        mov ecx, eax
        and eax, 0x1f
        sar ecx, 0x5
        lea esi, [eax + 8*eax]
        mov eax, dword ptr [4*ecx + rts_lowio_pages_10059260]
        lea edi, [4*ecx + rts_lowio_pages_10059260]
        shl esi, 0x2
        add eax, esi
        mov cl, byte ptr [eax + 0x4]
        test cl, 0x2
        jne native_1001b3dd
        test cl, 0x48
        je native_1001b276
        mov al, byte ptr [eax + 0x5]
        cmp al, 0xa
        je native_1001b276
        dec dword ptr [ebp + 0x10]
        mov byte ptr [ebx], al
        mov eax, dword ptr [edi]
        lea edx, [ebx + 0x1]
        mov dword ptr [ebp - 0x8], 0x1
        mov byte ptr [eax + esi + 0x5], 0xa
    native_1001b276:
        lea eax, [ebp - 0xc]
        push 0x0
        push eax
        mov eax, dword ptr [edi]
        push dword ptr [ebp + 0x10]
        push edx
        push dword ptr [eax + esi]
        call dword ptr [ReadFile]
        test eax, eax
        jne native_1001b2c8
        call dword ptr [GetLastError]
        push 0x5
        pop esi
        cmp eax, esi
        jne native_1001b2b0
        call rts_errno
        mov dword ptr [eax], 0x9
        call rts_doserrno
        mov dword ptr [eax], esi
        jmp native_1001b2c0
    native_1001b2b0:
        cmp eax, 0x6d
        je native_1001b3dd
        push eax
        call rts_dosmaperr
        pop ecx
    native_1001b2c0:
        or eax, -0x1
        jmp native_1001b3df
    native_1001b2c8:
        mov eax, dword ptr [edi]
        mov edx, dword ptr [ebp - 0xc]
        add dword ptr [ebp - 0x8], edx
        lea ecx, [eax + esi + 0x4]
        mov al, byte ptr [eax + esi + 0x4]
        test al, -0x80
        je native_1001b3d8
        test edx, edx
        je native_1001b2ed
        cmp byte ptr [ebx], 0xa
        jne native_1001b2ed
        or al, 0x4
        jmp native_1001b2ef
    native_1001b2ed:
        and al, -0x5
    native_1001b2ef:
        mov byte ptr [ecx], al
        mov eax, dword ptr [ebp + 0xc]
        mov ecx, dword ptr [ebp - 0x8]
        mov dword ptr [ebp + 0x10], eax
        add ecx, eax
        cmp eax, ecx
        mov dword ptr [ebp - 0x8], ecx
        jae native_1001b3d2
    native_1001b307:
        mov eax, dword ptr [ebp + 0x10]
        mov al, byte ptr [eax]
        cmp al, 0x1a
        je native_1001b3c2
        cmp al, 0xd
        je native_1001b323
        mov byte ptr [ebx], al
        inc ebx
        inc dword ptr [ebp + 0x10]
        jmp native_1001b3b4
    native_1001b323:
        dec ecx
        cmp dword ptr [ebp + 0x10], ecx
        jae native_1001b341
        mov eax, dword ptr [ebp + 0x10]
        inc eax
        cmp byte ptr [eax], 0xa
        jne native_1001b338
        add dword ptr [ebp + 0x10], 0x2
        jmp native_1001b396
    native_1001b338:
        mov byte ptr [ebx], 0xd
        inc ebx
        mov dword ptr [ebp + 0x10], eax
        jmp native_1001b3b4
    native_1001b341:
        lea eax, [ebp - 0xc]
        push 0x0
        push eax
        inc dword ptr [ebp + 0x10]
        lea eax, [ebp - 0x1]
        push 0x1
        push eax
        mov eax, dword ptr [edi]
        push dword ptr [eax + esi]
        call dword ptr [ReadFile]
        test eax, eax
        jne native_1001b369
        call dword ptr [GetLastError]
        test eax, eax
        jne native_1001b3b0
    native_1001b369:
        cmp dword ptr [ebp - 0xc], 0x0
        je native_1001b3b0
        mov eax, dword ptr [edi]
        test byte ptr [eax + esi + 0x4], 0x48
        je native_1001b38b
        mov al, byte ptr [ebp - 0x1]
        cmp al, 0xa
        je native_1001b396
        mov byte ptr [ebx], 0xd
        mov ecx, dword ptr [edi]
        inc ebx
        mov byte ptr [ecx + esi + 0x5], al
        jmp native_1001b3b4
    native_1001b38b:
        cmp ebx, dword ptr [ebp + 0xc]
        jne native_1001b39b
        cmp byte ptr [ebp - 0x1], 0xa
        jne native_1001b39b
    native_1001b396:
        mov byte ptr [ebx], 0xa
        jmp native_1001b3b3
    native_1001b39b:
        push 0x1
        push -0x1
        push dword ptr [ebp + 0x8]
        call rts_lseek_lk_1001b057
        add esp, 0xc
        cmp byte ptr [ebp - 0x1], 0xa
        je native_1001b3b4
    native_1001b3b0:
        mov byte ptr [ebx], 0xd
    native_1001b3b3:
        inc ebx
    native_1001b3b4:
        mov ecx, dword ptr [ebp - 0x8]
        cmp dword ptr [ebp + 0x10], ecx
        jb native_1001b307
        jmp native_1001b3d2
    native_1001b3c2:
        mov eax, dword ptr [edi]
        lea esi, [eax + esi + 0x4]
        mov al, byte ptr [esi]
        test al, 0x40
        jne native_1001b3d2
        or al, 0x2
        mov byte ptr [esi], al
    native_1001b3d2:
        sub ebx, dword ptr [ebp + 0xc]
        mov dword ptr [ebp - 0x8], ebx
    native_1001b3d8:
        mov eax, dword ptr [ebp - 0x8]
        jmp native_1001b3df
    native_1001b3dd:
        xor eax, eax
    native_1001b3df:
        pop edi
        pop esi
        pop ebx
        leave
        ret
    }
}
#pragma runtime_checks("", restore)

}
