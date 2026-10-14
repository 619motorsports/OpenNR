#include "crt_heap_startup.h"
#include "crt_integer_parse.h"

namespace nr2003::core {

__declspec(naked) std::int32_t __cdecl crt_select_heap_006d0ddd() {
    __asm {
        push ebp
        mov ebp, esp
        mov eax, 0x122c
        call crt_stack_probe_006c5af0
        lea eax, [ebp - 0x98]
        push ebx
        push eax
        mov dword ptr [ebp - 0x98], 0x94
        call dword ptr [GetVersionExA]
        test eax, eax
        je short loc_6d0e20
        cmp dword ptr [ebp - 0x88], 0x2
        jne short loc_6d0e20
        cmp dword ptr [ebp - 0x94], 0x5
        jb short loc_6d0e20
        push 0x1
        pop eax
        jmp loc_6d0f22
    loc_6d0e20:
        lea eax, [ebp - 0x122c]
        push 0x1090
        push eax
        push offset crt_heap_select_name_00700008
        call dword ptr [GetEnvironmentVariableA]
        test eax, eax
        je loc_6d0f0f
        xor ebx, ebx
        lea ecx, [ebp - 0x122c]
        cmp byte ptr [ebp - 0x122c], bl
        je short loc_6d0e62
    loc_6d0e4f:
        mov al, byte ptr [ecx]
        cmp al, 0x61
        jl short loc_6d0e5d
        cmp al, 0x7a
        jg short loc_6d0e5d
        sub al, 0x20
        mov byte ptr [ecx], al
    loc_6d0e5d:
        inc ecx
        cmp byte ptr [ecx], bl
        jne short loc_6d0e4f
    loc_6d0e62:
        lea eax, [ebp - 0x122c]
        push 0x16
        push eax
        push offset crt_global_heap_name_006ffff0
        call compare_n_006c4fe0
        add esp, 0xc
        test eax, eax
        jne short loc_6d0e84
        lea eax, [ebp - 0x122c]
        jmp short loc_6d0ecd
    loc_6d0e84:
        lea eax, [ebp - 0x19c]
        push 0x104
        push eax
        push ebx
        call dword ptr [GetModuleFileNameA]
        cmp byte ptr [ebp - 0x19c], bl
        lea ecx, [ebp - 0x19c]
        je short loc_6d0eb8
    loc_6d0ea5:
        mov al, byte ptr [ecx]
        cmp al, 0x61
        jl short loc_6d0eb3
        cmp al, 0x7a
        jg short loc_6d0eb3
        sub al, 0x20
        mov byte ptr [ecx], al
    loc_6d0eb3:
        inc ecx
        cmp byte ptr [ecx], bl
        jne short loc_6d0ea5
    loc_6d0eb8:
        lea eax, [ebp - 0x19c]
        push eax
        lea eax, [ebp - 0x122c]
        push eax
        call find_string_006c5910
        pop ecx
        pop ecx
    loc_6d0ecd:
        cmp eax, ebx
        je short loc_6d0f0f
        push 0x2c
        push eax
        call find_character_006c6190
        pop ecx
        cmp eax, ebx
        pop ecx
        je short loc_6d0f0f
        inc eax
        mov ecx, eax
        cmp byte ptr [eax], bl
        je short loc_6d0ef4
    loc_6d0ee6:
        cmp byte ptr [ecx], 0x3b
        jne short loc_6d0eef
        mov byte ptr [ecx], bl
        jmp short loc_6d0ef0
    loc_6d0eef:
        inc ecx
    loc_6d0ef0:
        cmp byte ptr [ecx], bl
        jne short loc_6d0ee6
    loc_6d0ef4:
        push 0xa
        push ebx
        push eax
        call crt_strtol_006c702b
        add esp, 0xc
        cmp eax, 0x2
        je short loc_6d0f22
        cmp eax, 0x3
        je short loc_6d0f22
        cmp eax, 0x1
        je short loc_6d0f22
    loc_6d0f0f:
        lea eax, [ebp - 0x4]
        push eax
        call crt_module_linker_version_006d0db0
        cmp byte ptr [ebp - 0x4], 0x6
        pop ecx
        sbb eax, eax
        add eax, 0x3
    loc_6d0f22:
        pop ebx
        leave
        ret
    }
}

}
