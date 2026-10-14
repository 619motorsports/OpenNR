#include "context_protected.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::network {

__declspec(naked) void __cdecl destroy_protected_contexts_005c21b0() {
    __asm {
        push ebp
        mov ebp, esp
        sub esp, 0x24
        push ebx
        push esi
        push edi
        mov eax, offset socket_context_storage_00f0d698 + 0x33096
        mov dword ptr [ebp - 0x8], 0x2c
        jmp producer_5c21ca
    producer_5c21c7:
        mov eax, dword ptr [ebp - 0x4]
    producer_5c21ca:
        mov ebx, dword ptr [eax - 0x1285]
        sub eax, 0x128d
        mov dword ptr [ebp - 0x4], eax
        mov eax, dword ptr [protected_pool_00f6eafc + 0x4]
        xor esi, esi
        xor edx, edx
        test eax, eax
        mov edi, 0x600
        jle producer_5c2237
        xor ecx, ecx
    producer_5c21ec:
        mov eax, dword ptr [protected_pool_00f6eafc + 0x8]
        add eax, ecx
        mov dword ptr [ebp - 0xc], eax
        mov eax, dword ptr [ebp - 0xc]
        _emit 0xF0
        inc dword ptr [eax]
        mov eax, 0x1
        je producer_5c2204
        dec eax
    producer_5c2204:
        mov dword ptr [ebp - 0x10], eax
        mov eax, dword ptr [ebp - 0x10]
        test eax, eax
        mov eax, dword ptr [protected_pool_00f6eafc + 0x8]
        je producer_5c221f
        cmp dword ptr [ecx + eax + 0x4], edi
        jge producer_5c221f
        mov edi, dword ptr [ecx + eax + 0x4]
        mov edx, esi
    producer_5c221f:
        add eax, ecx
        mov dword ptr [ebp - 0xc], eax
        mov eax, dword ptr [ebp - 0xc]
        _emit 0xF0
        dec dword ptr [eax]
        mov eax, dword ptr [protected_pool_00f6eafc + 0x4]
        inc esi
        add ecx, 0xc
        cmp esi, eax
        jl producer_5c21ec
    producer_5c2237:
        mov eax, dword ptr [protected_pool_00f6eafc + 0x8]
        lea ecx, [edx + 2*edx]
        shl ecx, 0x2
        add eax, ecx
        mov dword ptr [ebp - 0xc], eax
        mov eax, dword ptr [ebp - 0xc]
        _emit 0xF0
        inc dword ptr [eax]
        mov eax, 0x1
        je producer_5c2255
        dec eax
    producer_5c2255:
        mov dword ptr [ebp - 0x14], eax
        mov eax, dword ptr [ebp - 0x14]
        test eax, eax
        jne producer_5c227b
        mov eax, dword ptr [protected_pool_00f6eafc + 0x8]
        add ecx, eax
        mov dword ptr [ebp - 0xc], ecx
        mov eax, dword ptr [ebp - 0xc]
        _emit 0xF0
        dec dword ptr [eax]
        lea eax, [edx + 0x1]
        cdq
        idiv dword ptr [protected_pool_00f6eafc + 0x4]
        jmp producer_5c2237
    producer_5c227b:
        lea ecx, [edx + 2*edx]
        mov edx, dword ptr [protected_pool_00f6eafc + 0x8]
        lea eax, [edx + 4*ecx]
        mov dword ptr [ebp - 0xc], eax
        mov ecx, dword ptr [eax + 0x8]
        mov dword ptr [eax + 0x8], ebx
        mov edx, dword ptr [eax + 0x4]
        mov dword ptr [ebx], ecx
        inc edx
        mov dword ptr [eax + 0x4], edx
        mov eax, dword ptr [ebp - 0xc]
        _emit 0xF0
        dec dword ptr [eax]
        mov eax, dword ptr [ebp - 0x4]
        xor esi, esi
        xor edx, edx
        mov edi, 0x600
        mov ebx, dword ptr [eax]
        mov eax, dword ptr [protected_pool_00f6eafc + 0x4]
        test eax, eax
        jle producer_5c2303
        xor ecx, ecx
    producer_5c22b8:
        mov eax, dword ptr [protected_pool_00f6eafc + 0x8]
        add eax, ecx
        mov dword ptr [ebp - 0xc], eax
        mov eax, dword ptr [ebp - 0xc]
        _emit 0xF0
        inc dword ptr [eax]
        mov eax, 0x1
        je producer_5c22d0
        dec eax
    producer_5c22d0:
        mov dword ptr [ebp - 0x18], eax
        mov eax, dword ptr [ebp - 0x18]
        test eax, eax
        mov eax, dword ptr [protected_pool_00f6eafc + 0x8]
        je producer_5c22eb
        cmp dword ptr [ecx + eax + 0x4], edi
        jge producer_5c22eb
        mov edi, dword ptr [ecx + eax + 0x4]
        mov edx, esi
    producer_5c22eb:
        add eax, ecx
        mov dword ptr [ebp - 0xc], eax
        mov eax, dword ptr [ebp - 0xc]
        _emit 0xF0
        dec dword ptr [eax]
        mov eax, dword ptr [protected_pool_00f6eafc + 0x4]
        inc esi
        add ecx, 0xc
        cmp esi, eax
        jl producer_5c22b8
    producer_5c2303:
        mov eax, dword ptr [protected_pool_00f6eafc + 0x8]
        lea ecx, [edx + 2*edx]
        shl ecx, 0x2
        add eax, ecx
        mov dword ptr [ebp - 0xc], eax
        mov eax, dword ptr [ebp - 0xc]
        _emit 0xF0
        inc dword ptr [eax]
        mov eax, 0x1
        je producer_5c2321
        dec eax
    producer_5c2321:
        mov dword ptr [ebp - 0x1c], eax
        mov eax, dword ptr [ebp - 0x1c]
        test eax, eax
        jne producer_5c2347
        mov eax, dword ptr [protected_pool_00f6eafc + 0x8]
        add ecx, eax
        mov dword ptr [ebp - 0xc], ecx
        mov eax, dword ptr [ebp - 0xc]
        _emit 0xF0
        dec dword ptr [eax]
        lea eax, [edx + 0x1]
        cdq
        idiv dword ptr [protected_pool_00f6eafc + 0x4]
        jmp producer_5c2303
    producer_5c2347:
        lea ecx, [edx + 2*edx]
        mov edx, dword ptr [protected_pool_00f6eafc + 0x8]
        lea eax, [edx + 4*ecx]
        mov dword ptr [ebp - 0xc], eax
        mov ecx, dword ptr [eax + 0x8]
        mov dword ptr [eax + 0x8], ebx
        mov edx, dword ptr [eax + 0x4]
        mov dword ptr [ebx], ecx
        inc edx
        mov dword ptr [eax + 0x4], edx
        mov eax, dword ptr [ebp - 0xc]
        _emit 0xF0
        dec dword ptr [eax]
        mov eax, dword ptr [ebp - 0x4]
        xor esi, esi
        xor edx, edx
        mov edi, 0x600
        mov ebx, dword ptr [eax + 0x4]
        mov eax, dword ptr [protected_pool_00f6eafc + 0x4]
        test eax, eax
        jle producer_5c23d0
        xor ecx, ecx
    producer_5c2385:
        mov eax, dword ptr [protected_pool_00f6eafc + 0x8]
        add eax, ecx
        mov dword ptr [ebp - 0xc], eax
        mov eax, dword ptr [ebp - 0xc]
        _emit 0xF0
        inc dword ptr [eax]
        mov eax, 0x1
        je producer_5c239d
        dec eax
    producer_5c239d:
        mov dword ptr [ebp - 0x20], eax
        mov eax, dword ptr [ebp - 0x20]
        test eax, eax
        mov eax, dword ptr [protected_pool_00f6eafc + 0x8]
        je producer_5c23b8
        cmp dword ptr [ecx + eax + 0x4], edi
        jge producer_5c23b8
        mov edi, dword ptr [ecx + eax + 0x4]
        mov edx, esi
    producer_5c23b8:
        add eax, ecx
        mov dword ptr [ebp - 0xc], eax
        mov eax, dword ptr [ebp - 0xc]
        _emit 0xF0
        dec dword ptr [eax]
        mov eax, dword ptr [protected_pool_00f6eafc + 0x4]
        inc esi
        add ecx, 0xc
        cmp esi, eax
        jl producer_5c2385
    producer_5c23d0:
        mov eax, dword ptr [protected_pool_00f6eafc + 0x8]
        lea ecx, [edx + 2*edx]
        shl ecx, 0x2
        add eax, ecx
        mov dword ptr [ebp - 0xc], eax
        mov eax, dword ptr [ebp - 0xc]
        _emit 0xF0
        inc dword ptr [eax]
        mov eax, 0x1
        je producer_5c23ee
        dec eax
    producer_5c23ee:
        mov dword ptr [ebp - 0x24], eax
        mov eax, dword ptr [ebp - 0x24]
        test eax, eax
        jne producer_5c2414
        mov eax, dword ptr [protected_pool_00f6eafc + 0x8]
        add ecx, eax
        mov dword ptr [ebp - 0xc], ecx
        mov eax, dword ptr [ebp - 0xc]
        _emit 0xF0
        dec dword ptr [eax]
        lea eax, [edx + 0x1]
        cdq
        idiv dword ptr [protected_pool_00f6eafc + 0x4]
        jmp producer_5c23d0
    producer_5c2414:
        lea ecx, [edx + 2*edx]
        mov edx, dword ptr [protected_pool_00f6eafc + 0x8]
        lea eax, [edx + 4*ecx]
        mov dword ptr [ebp - 0xc], eax
        mov ecx, dword ptr [eax + 0x8]
        mov dword ptr [eax + 0x8], ebx
        mov edx, dword ptr [eax + 0x4]
        mov dword ptr [ebx], ecx
        inc edx
        mov dword ptr [eax + 0x4], edx
        mov eax, dword ptr [ebp - 0xc]
        _emit 0xF0
        dec dword ptr [eax]
        mov eax, dword ptr [ebp - 0x4]
        add eax, 0xc
        push eax
        call destroy_protected_lock_005f5880
        mov eax, dword ptr [ebp - 0x8]
        add esp, 0x4
        dec eax
        mov dword ptr [ebp - 0x8], eax
        jne producer_5c21c7
        pop edi
        pop esi
        pop ebx
        mov esp, ebp
        pop ebp
        ret
    }
}

}

