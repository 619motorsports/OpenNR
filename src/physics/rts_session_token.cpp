#include "rts_session_token.h"
#include "rts_deferred_loader.h"

#pragma runtime_checks("", off)
namespace nr::physics {
// rts.dll 100145E0, 101 bytes. Keep the original tokenizer words and late output home.
__declspec(naked) char* __cdecl rts_get_token_100145e0(const char*, char*, char**) {
    __asm {
        mov	edx, dword ptr [esp + 08h]
        cmp	byte ptr [edx], 00h
        jne	token_100145ec
        xor	eax, eax
        ret
    token_100145ec:
        push	esi
        push	edi
        mov	edi, edx
        or	ecx, -01h
        xor	eax, eax
        repne scasb
        mov	eax, dword ptr [esp + 0ch]
        not	ecx
        dec	ecx
        push	eax
        mov	esi, ecx
        push	edx
        add	esi, edx
        call rts_strtok_10017b04
        mov	edx, eax
        add	esp, 08h
        test	edx, edx
        jne	token_1001461b
        mov	ecx, dword ptr [esp + 014h]
        pop	edi
        mov	dword ptr [ecx], esi
        pop	esi
        ret
    token_1001461b:
        mov	edi, edx
        or	ecx, -01h
        xor	eax, eax
        repne scasb
        not	ecx
        dec	ecx
        lea	eax, [ecx + edx + 01h]
        cmp	eax, esi
        jae	token_1001463a
        mov	ecx, dword ptr [esp + 014h]
        pop	edi
        pop	esi
        mov	dword ptr [ecx], eax
        mov	eax, edx
        ret
    token_1001463a:
        mov	eax, dword ptr [esp + 014h]
        pop	edi
        mov	dword ptr [eax], esi
        mov	eax, edx
        pop	esi
        ret
    }
}
}
#pragma runtime_checks("", restore)
