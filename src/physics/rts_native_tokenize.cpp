#include "rts_deferred_loader.h"

namespace nr::physics {

#pragma runtime_checks("", off)
// rts.dll 10017B04, 164 bytes. The public delimiter word becomes the thread pointer.
__declspec(naked) char* __cdecl rts_strtok_10017b04(char*, const char*) {
    __asm {
        push	ebp
        mov	ebp, esp
        sub	esp, 020h
        push	ebx
        push	esi
        mov	esi, dword ptr [ebp + 0ch]
        push	edi
        call rts_getptd
        push	08h
        mov	dword ptr [ebp + 0ch], eax
        pop	ecx
        xor	eax, eax
        lea	edi, [ebp - 020h]
        push	07h
        rep stosd
        pop	edi
    token_10017b25:
        mov	dl, byte ptr [esi]
        mov	bl, 01h
        movzx	ecx, dl
        mov	eax, ecx
        and	ecx, edi
        shr	eax, 03h
        shl	bl, cl
        lea	eax, [ebp + eax - 020h]
        or	byte ptr [eax], bl
        inc	esi
        test	dl, dl
        jne	token_10017b25
        mov	edx, dword ptr [ebp + 08h]
        test	edx, edx
        jne	token_10017b4d
        mov	eax, dword ptr [ebp + 0ch]
        mov	edx, dword ptr [eax + 018h]
    token_10017b4d:
        mov	al, byte ptr [edx]
        push	01h
        movzx	esi, al
        mov	ecx, esi
        pop	ebx
        and	ecx, edi
        shl	ebx, cl
        shr	esi, 03h
        mov	cl, byte ptr [ebp + esi - 020h]
        test	cl, bl
        je	token_10017b6d
        test	al, al
        je	token_10017b6d
        inc	edx
        jmp	token_10017b4d
    token_10017b6d:
        mov	ebx, edx
    token_10017b6f:
        mov	al, byte ptr [edx]
        test	al, al
        je	token_10017b93
        movzx	esi, al
        mov	ecx, esi
        push	01h
        and	ecx, edi
        pop	eax
        shl	eax, cl
        shr	esi, 03h
        mov	cl, byte ptr [ebp + esi - 020h]
        test	cl, al
        jne	token_10017b8f
        inc	edx
        jmp	token_10017b6f
    token_10017b8f:
        and	byte ptr [edx], 00h
        inc	edx
    token_10017b93:
        mov	eax, dword ptr [ebp + 0ch]
        pop	edi
        pop	esi
        mov	dword ptr [eax + 018h], edx
        mov	eax, ebx
        sub	eax, edx
        neg	eax
        sbb	eax, eax
        and	eax, ebx
        pop	ebx
        leave
        ret
    }
}
#pragma runtime_checks("", restore)

// rts.dll 0x10017bb0, 62 bytes. The complete local bitmap holds all 256 possible BYTE values.
std::uint32_t __cdecl rts_strspn_10017bb0(const char* text, const char* accepted) {
    std::uint32_t bits[8]{};
    auto* set = reinterpret_cast<const volatile std::uint8_t*>(accepted);
    for (;;) {
        const auto character = *set;
        if (character == 0) break;
        ++set;
        bits[character >> 5] |= 1U << (character & 31);
    }
    auto* cursor = reinterpret_cast<const volatile std::uint8_t*>(text);
    std::uint32_t length = 0;
    for (;;) {
        const auto character = *cursor;
        if (character == 0) return length;
        ++cursor;
        if ((bits[character >> 5] & (1U << (character & 31))) == 0) return length;
        ++length;
    }
}

}
