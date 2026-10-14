#include "crt_small_heap.h"
#include "crt_old_small_heap.h"

namespace nr2003::core {

__declspec(naked) std::int32_t __cdecl crt_set_small_heap_threshold_006d1206(std::uint32_t) {
    __asm {
        push ebp
        mov ebp, esp
        mov eax, dword ptr [crt_heap_mode_00faeb6c]
        push esi
        cmp eax, 3
        jne short loc_6d122c
        mov eax, dword ptr [ebp + 8]
        cmp eax, 0x3f8
        ja loc_6d12b4
        mov dword ptr [crt_small_heap_threshold_00faeb64], eax
        jmp loc_6d12af
    loc_6d122c:
        cmp eax, 2
        jne short loc_6d1247
        mov eax, dword ptr [ebp + 8]
        add eax, 0xf
        and al, 0xf0
        cmp eax, 0x780
        ja short loc_6d12b4
        mov dword ptr [crt_old_small_heap_threshold_0075fb3c], eax
        jmp short loc_6d12af
    loc_6d1247:
        cmp eax, 1
        jne short loc_6d12b4
        mov esi, dword ptr [ebp + 8]
        test esi, esi
        jbe short loc_6d12b4
        lea eax, [ebp + 8]
        push eax
        call crt_module_linker_version_006d0db0
        cmp byte ptr [ebp + 8], 6
        pop ecx
        jb short loc_6d1288
        cmp esi, 0x3f8
        ja short loc_6d12b4
        push esi
        call initialize_small_heap_006d12b9
        test eax, eax
        pop ecx
        je short loc_6d12b4
        mov dword ptr [crt_small_heap_threshold_00faeb64], esi
        mov dword ptr [crt_heap_mode_00faeb6c], 3
        jmp short loc_6d12af
    loc_6d1288:
        add esi, 0xf
        and esi, -0x10
        cmp esi, 0x780
        ja short loc_6d12b4
        call create_old_small_region_006d2222
        test eax, eax
        je short loc_6d12b4
        mov dword ptr [crt_old_small_heap_threshold_0075fb3c], esi
        mov dword ptr [crt_heap_mode_00faeb6c], 2
    loc_6d12af:
        push 1
        pop eax
        jmp short loc_6d12b6
    loc_6d12b4:
        xor eax, eax
    loc_6d12b6:
        pop esi
        pop ebp
        ret
    }
}

}
