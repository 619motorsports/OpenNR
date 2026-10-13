#include "crt_termination.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::core {

void __cdecl crt_normal_exit_006c7abf(std::int32_t code) { crt_finalize_exit_006c7aff(code, 0, 0); }
void __cdecl crt_cleanup_exit_006c7ae1() { crt_finalize_exit_006c7aff(0, 0, 1); }
void __cdecl crt_quick_cleanup_exit_006c7af0() { crt_finalize_exit_006c7aff(0, 1, 1); }

__declspec(naked) void __cdecl crt_finalize_exit_006c7aff(std::int32_t, std::int32_t, std::int32_t) {
    __asm {
        push edi
        call lock_exit_array_006c7ba4
        push 1
        pop edi
        cmp dword ptr [crt_exit_finished_00f9f23c], edi
        jne finalize_7b21
        push dword ptr [esp + 8]
        call GetCurrentProcess
        push eax
        call TerminateProcess
    finalize_7b21:
        cmp dword ptr [esp + 0Ch], 0
        push ebx
        mov ebx, dword ptr [esp + 14h]
        mov dword ptr [crt_exit_started_00f9f238], edi
        mov byte ptr [crt_exit_returns_00f9f234], bl
        jne finalize_7b75
        mov eax, dword ptr [exit_functions_00fafcb0]
        test eax, eax
        je finalize_7b64
        mov ecx, dword ptr [exit_next_00fafcac]
        push esi
        lea esi, [ecx - 4]
        cmp esi, eax
        jb finalize_7b63
    finalize_7b50:
        mov eax, dword ptr [esi]
        test eax, eax
        je finalize_7b58
        call eax
    finalize_7b58:
        sub esi, 4
        cmp esi, dword ptr [exit_functions_00fafcb0]
        jae finalize_7b50
    finalize_7b63:
        pop esi
    finalize_7b64:
        push offset crt_preterminators_0071e7d0 + 0Ch
        push offset crt_preterminators_0071e7d0
        call crt_run_table_006c7bb6
        pop ecx
        pop ecx
    finalize_7b75:
        push offset crt_terminators_0071e7e0 + 8
        push offset crt_terminators_0071e7e0
        call crt_run_table_006c7bb6
        pop ecx
        pop ecx
        test ebx, ebx
        pop ebx
        je finalize_7b92
        call unlock_exit_array_006c7bad
        pop edi
        ret
    finalize_7b92:
        push dword ptr [esp + 8]
        mov dword ptr [crt_exit_finished_00f9f23c], edi
        call ExitProcess
        pop edi
        ret
    }
}

}
