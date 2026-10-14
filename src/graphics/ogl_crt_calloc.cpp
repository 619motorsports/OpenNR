#include "ogl_crt_tls.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error This native SEH frame requires MSVC x86.
#endif

namespace nr::graphics {

const OglTextScope ogl_calloc_scopes_10067568[2] = {
    {-1, nullptr, reinterpret_cast<const unsigned char*>(&allocate_zero_ogl_blocks_1005c32d) + 0x94},
    {-1, nullptr, reinterpret_cast<const unsigned char*>(&allocate_zero_ogl_blocks_1005c32d) + 0x11d},
};

// 1005C32D: 289 main bytes plus two 14-byte native unwind entries.
__declspec(naked) void* __cdecl allocate_zero_ogl_blocks_1005c32d(std::uint32_t, std::uint32_t) {
    __asm {
        push ebp
        mov ebp, esp
        push -0x1
        PUSH offset ogl_calloc_scopes_10067568
        PUSH offset ogl_exception_handler_10061aa8
        mov eax, dword ptr fs:[0x0]
        push eax
        mov dword ptr fs:[0x0], esp
        sub esp, 0x18
        push ebx
        push esi
        push edi
        mov esi, dword ptr [ebp + 0x8]
        imul esi, dword ptr [ebp + 0xc]
        mov dword ptr [ebp + 0xc], esi
        mov dword ptr [ebp - 0x1c], esi
        cmp esi, -0x20
        ja loc_1005c376
        xor ebx, ebx
        cmp esi, ebx
        jne loc_1005c36b
        push 0x1
        pop esi
    loc_1005c36b:
        add esi, 0xf
        and esi, -0x10
        mov dword ptr [ebp + 0xc], esi
        jmp loc_1005c378
    loc_1005c376:
        xor ebx, ebx
    loc_1005c378:
        mov dword ptr [ebp - 0x20], ebx
        cmp esi, -0x20
        ja loc_1005c42c
        mov eax, dword ptr [ogl_heap_mode_101943e8]
        cmp eax, 0x3
        jne loc_1005c3cf
        mov edi, dword ptr [ebp - 0x1c]
        cmp edi, dword ptr [ogl_small_heap_limit_101943e0]
        ja loc_1005c415
        push 0x9
        call lock_ogl_locale_1005b7e6
        pop ecx
        mov dword ptr [ebp - 0x4], ebx
        push edi
        call allocate_ogl_small_block_100606fa
        pop ecx
        mov dword ptr [ebp - 0x20], eax
        or dword ptr [ebp - 0x4], -0x1
        call loc_1005c3c6
        cmp dword ptr [ebp - 0x20], ebx
        je loc_1005c41a
        push dword ptr [ebp - 0x1c]
        jmp loc_1005c409
    loc_1005c3c1:
        xor ebx, ebx
        mov esi, dword ptr [ebp + 0xc]
    loc_1005c3c6:
        push 0x9
        call unlock_ogl_locale_1005b847
        pop ecx
        _emit 0c3h
    loc_1005c3cf:
        cmp eax, 0x2
        jne loc_1005c415
        cmp esi, dword ptr [ogl_legacy_small_limit_10074f24]
        ja loc_1005c415
        push 0x9
        call lock_ogl_locale_1005b7e6
        pop ecx
        mov dword ptr [ebp - 0x4], 0x1
        mov eax, esi
        shr eax, 0x4
        push eax
        call allocate_ogl_legacy_block_1006119d
        pop ecx
        mov dword ptr [ebp - 0x20], eax
        or dword ptr [ebp - 0x4], -0x1
        call loc_1005c44f
        cmp dword ptr [ebp - 0x20], ebx
        je loc_1005c41a
        push esi
    loc_1005c409:
        push ebx
        push dword ptr [ebp - 0x20]
        call zero_ogl_memory_1005ffc0
        add esp, 0xc
    loc_1005c415:
        cmp dword ptr [ebp - 0x20], ebx
        jne loc_1005c458
    loc_1005c41a:
        push esi
        push 0x8
        push dword ptr [ogl_heap_handle_101943e4]
        CALL HeapAlloc
        mov dword ptr [ebp - 0x20], eax
    loc_1005c42c:
        cmp dword ptr [ebp - 0x20], ebx
        jne loc_1005c458
        cmp dword ptr [ogl_malloc_retry_1017ab5c], ebx
        je loc_1005c458
        push esi
        call call_ogl_new_handler_10061572
        pop ecx
        test eax, eax
        jne loc_1005c378
        jmp loc_1005c45b
    loc_1005c44a:
        xor ebx, ebx
        mov esi, dword ptr [ebp + 0xc]
    loc_1005c44f:
        push 0x9
        call unlock_ogl_locale_1005b847
        pop ecx
        _emit 0c3h
    loc_1005c458:
        mov eax, dword ptr [ebp - 0x20]
    loc_1005c45b:
        mov ecx, dword ptr [ebp - 0x10]
        mov dword ptr fs:[0x0], ecx
        pop edi
        pop esi
        pop ebx
        leave
        _emit 0c3h
    }
}

}
