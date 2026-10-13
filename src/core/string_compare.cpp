#include "crt_strings.h"

namespace nr2003::core {

std::uint32_t locale_identifier_00f9f3a8{};
volatile LONG locale_writers_00faec8c{};
volatile LONG locale_readers_00faec90{};

__declspec(naked) std::int32_t __cdecl compare_strings_006c6530(const char*, const char*) {
    __asm {
        push ebp
        mov ebp, esp
        push edi
        push esi
        push ebx
        mov esi, dword ptr [ebp + 0Ch]
        mov edi, dword ptr [ebp + 8]
        cmp locale_identifier_00f9f3a8, 0
        jnz localized_compare
        mov al, 0FFh
        mov edi, edi
    ascii_next:
        or al, al
        jz ascii_return
        mov al, byte ptr [esi]
        inc esi
        mov ah, byte ptr [edi]
        inc edi
        cmp ah, al
        jz ascii_next
        sub al, 41h
        cmp al, 1Ah
        sbb cl, cl
        and cl, 20h
        add al, cl
        add al, 41h
        xchg ah, al
        sub al, 41h
        cmp al, 1Ah
        sbb cl, cl
        and cl, 20h
        add al, cl
        add al, 41h
        cmp al, ah
        jz ascii_next
        sbb al, al
        sbb al, -1
    ascii_return:
        movsx eax, al
        jmp finish_compare
    localized_compare:
        lock inc locale_readers_00faec90
        cmp locale_writers_00faec8c, 0
        jg locale_requires_lock
        push 0
        jmp locale_begin
    locale_requires_lock:
        lock dec locale_readers_00faec90
        push 13h
        call crt_lock_006d0236
        mov dword ptr [esp], 1
    locale_begin:
        mov eax, 0FFh
        xor ebx, ebx
        nop
    locale_next:
        or al, al
        jz locale_release
        mov al, byte ptr [esi]
        inc esi
        mov bl, byte ptr [edi]
        inc edi
        cmp al, bl
        jz locale_next
        push eax
        push ebx
        call locale_lower_006c62c3
        mov ebx, eax
        add esp, 4
        call locale_lower_006c62c3
        add esp, 4
        cmp bl, al
        jz locale_next
        sbb eax, eax
        sbb eax, -1
    locale_release:
        mov ebx, eax
        pop eax
        or eax, eax
        jnz release_locale_lock
        lock dec locale_readers_00faec90
        jmp locale_result
    release_locale_lock:
        push 13h
        call crt_unlock_006d0297
        add esp, 4
    locale_result:
        mov eax, ebx
    finish_compare:
        pop ebx
        pop esi
        pop edi
        leave
        ret
    }
}

}
