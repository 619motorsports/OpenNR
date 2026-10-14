#include "context_protected_values.h"
#include "core/game_main.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::network {

using nr2003::core::rdtsc_005cfcfc;

__declspec(naked) void* __fastcall relocate_protected_0051c5d0(void*, void*, void*) {
    __asm {
        push ebp
        mov ebp, esp
        sub esp, 0xc
        mov al, byte ptr [protected_pool_ready_00f7212a]
        push ebx
        xor ebx, ebx
        push esi
        test al, al
        push edi
        mov dword ptr [ebp - 0x4], ecx
        jne protected_51c6bc
        xor edx, edx
        mov dword ptr [protected_pool_00f6eafc], 0x4
        mov dword ptr [protected_pool_00f6eafc + 0x8], offset protected_pool_storage_00f70918
        mov dword ptr [protected_pool_00f6eafc + 0x4], 0x5
        mov edi, offset protected_pool_storage_00f70918 + 0x3C
        xor eax, eax
    protected_51c612:
        mov ecx, dword ptr [protected_pool_00f6eafc + 0x8]
        inc edx
        mov dword ptr [eax + ecx], 0xffffffff
        mov ecx, dword ptr [protected_pool_00f6eafc + 0x8]
        mov dword ptr [eax + ecx + 0x8], ebx
        mov ecx, dword ptr [protected_pool_00f6eafc + 0x8]
        mov dword ptr [eax + ecx + 0x4], ebx
        mov ecx, dword ptr [protected_pool_00f6eafc + 0x4]
        add eax, 0xc
        cmp edx, ecx
        jl protected_51c612
        mov ecx, dword ptr [protected_pool_00f6eafc]
        mov eax, 0x17c4
        cdq
        idiv ecx
        xor esi, esi
        imul eax, ecx
        add eax, offset protected_pool_storage_00f70918 + 0x3C
        cmp eax, offset protected_pool_storage_00f70918 + 0x3C
        jbe protected_51c6a6
    protected_51c660:
        mov ecx, dword ptr [protected_pool_00f6eafc + 0x8]
        lea edx, [esi + 2*esi]
        shl edx, 0x2
        mov ecx, dword ptr [edx + ecx + 0x8]
        mov dword ptr [edi], ecx
        mov ecx, dword ptr [protected_pool_00f6eafc + 0x8]
        mov dword ptr [edx + ecx + 0x8], edi
        mov ecx, dword ptr [protected_pool_00f6eafc + 0x8]
        mov ebx, dword ptr [edx + ecx + 0x4]
        inc ebx
        mov dword ptr [edx + ecx + 0x4], ebx
        mov ebx, dword ptr [protected_pool_00f6eafc]
        mov ecx, dword ptr [protected_pool_00f6eafc + 0x4]
        add edi, ebx
        inc esi
        cmp esi, ecx
        jne protected_51c6a0
        xor esi, esi
    protected_51c6a0:
        cmp edi, eax
        jb protected_51c660
        xor ebx, ebx
    protected_51c6a6:
        mov ecx, dword ptr [ebp - 0x4]
        push 0x4
        push offset protected_mask_00f72118
        mov byte ptr [protected_pool_ready_00f7212a], 0x1
        call refill_key_004f68c0
    protected_51c6bc:
        mov eax, dword ptr [ebp + 0x8]
        xor esi, esi
        mov dword ptr [ebp - 0x8], eax
        mov edx, dword ptr [eax]
        mov eax, dword ptr [protected_pool_00f6eafc + 0x4]
        cmp eax, ebx
        mov dword ptr [ebp - 0xc], edx
        jle protected_51c758
        xor edx, edx
    protected_51c6d8:
        mov eax, dword ptr [protected_pool_00f6eafc + 0x8]
        lea ecx, [edx + eax]
        mov dword ptr [ebp + 0x8], ecx
        mov eax, dword ptr [ebp + 0x8]
        _emit 0xF0
        inc dword ptr [eax]
        mov eax, 0x1
        je protected_51c6f1
        dec eax
    protected_51c6f1:
        mov dword ptr [ebp - 0x4], eax
        mov eax, dword ptr [ebp - 0x4]
        mov ecx, dword ptr [protected_pool_00f6eafc + 0x8]
        cmp eax, ebx
        je protected_51c707
        cmp dword ptr [edx + ecx + 0x8], ebx
        jne protected_51c722
    protected_51c707:
        lea eax, [edx + ecx]
        mov dword ptr [ebp + 0x8], eax
        mov eax, dword ptr [ebp + 0x8]
        _emit 0xF0
        dec dword ptr [eax]
        mov eax, dword ptr [protected_pool_00f6eafc + 0x4]
        inc esi
        add edx, 0xc
        cmp esi, eax
        jl protected_51c6d8
        jmp protected_51c758
    protected_51c722:
        lea eax, [esi + 2*esi]
        shl eax, 0x2
        mov edx, dword ptr [eax + ecx + 0x8]
        mov esi, dword ptr [eax + ecx + 0x8]
        mov esi, dword ptr [esi]
        mov dword ptr [eax + ecx + 0x8], esi
        mov ecx, dword ptr [protected_pool_00f6eafc + 0x8]
        mov esi, dword ptr [eax + ecx + 0x4]
        dec esi
        mov dword ptr [eax + ecx + 0x4], esi
        mov ecx, dword ptr [protected_pool_00f6eafc + 0x8]
        add eax, ecx
        mov dword ptr [ebp + 0x8], eax
        mov eax, dword ptr [ebp + 0x8]
        _emit 0xF0
        dec dword ptr [eax]
        mov ebx, edx
    protected_51c758:
        mov eax, dword ptr [protected_pool_00f6eafc + 0x4]
        xor esi, esi
        xor edx, edx
        mov edi, 0x600
        test eax, eax
        jle protected_51c7b7
        xor ecx, ecx
    protected_51c76c:
        mov eax, dword ptr [protected_pool_00f6eafc + 0x8]
        add eax, ecx
        mov dword ptr [ebp + 0x8], eax
        mov eax, dword ptr [ebp + 0x8]
        _emit 0xF0
        inc dword ptr [eax]
        mov eax, 0x1
        je protected_51c784
        dec eax
    protected_51c784:
        mov dword ptr [ebp - 0x4], eax
        mov eax, dword ptr [ebp - 0x4]
        test eax, eax
        mov eax, dword ptr [protected_pool_00f6eafc + 0x8]
        je protected_51c79f
        cmp dword ptr [ecx + eax + 0x4], edi
        jge protected_51c79f
        mov edi, dword ptr [ecx + eax + 0x4]
        mov edx, esi
    protected_51c79f:
        add eax, ecx
        mov dword ptr [ebp + 0x8], eax
        mov eax, dword ptr [ebp + 0x8]
        _emit 0xF0
        dec dword ptr [eax]
        mov eax, dword ptr [protected_pool_00f6eafc + 0x4]
        inc esi
        add ecx, 0xc
        cmp esi, eax
        jl protected_51c76c
    protected_51c7b7:
        mov eax, dword ptr [protected_pool_00f6eafc + 0x8]
        lea ecx, [edx + 2*edx]
        shl ecx, 0x2
        add eax, ecx
        mov dword ptr [ebp + 0x8], eax
        mov eax, dword ptr [ebp + 0x8]
        _emit 0xF0
        inc dword ptr [eax]
        mov eax, 0x1
        je protected_51c7d5
        dec eax
    protected_51c7d5:
        mov dword ptr [ebp - 0x4], eax
        mov eax, dword ptr [ebp - 0x4]
        test eax, eax
        jne protected_51c7fb
        mov eax, dword ptr [protected_pool_00f6eafc + 0x8]
        add ecx, eax
        mov dword ptr [ebp + 0x8], ecx
        mov eax, dword ptr [ebp + 0x8]
        _emit 0xF0
        dec dword ptr [eax]
        lea eax, [edx + 0x1]
        cdq
        idiv dword ptr [protected_pool_00f6eafc + 0x4]
        jmp protected_51c7b7
    protected_51c7fb:
        mov ecx, dword ptr [protected_pool_00f6eafc + 0x8]
        lea eax, [edx + 2*edx]
        shl eax, 0x2
        mov edx, dword ptr [eax + ecx + 0x8]
        mov ecx, dword ptr [ebp - 0x8]
        mov dword ptr [ecx], edx
        mov edx, dword ptr [protected_pool_00f6eafc + 0x8]
        mov dword ptr [eax + edx + 0x8], ecx
        mov ecx, dword ptr [protected_pool_00f6eafc + 0x8]
        mov edx, dword ptr [eax + ecx + 0x4]
        inc edx
        mov dword ptr [eax + ecx + 0x4], edx
        mov ecx, dword ptr [protected_pool_00f6eafc + 0x8]
        add eax, ecx
        mov dword ptr [ebp + 0x8], eax
        mov eax, dword ptr [ebp + 0x8]
        _emit 0xF0
        dec dword ptr [eax]
        mov edx, dword ptr [ebp - 0xc]
        pop edi
        mov dword ptr [ebx], edx
        mov eax, ebx
        pop esi
        pop ebx
        mov esp, ebp
        pop ebp
        ret 0x4
    }
}

}

