#include "session_result_named_startup.h"
#include "interface_startup.h"
#include "network/session_result_native_construction.h"
namespace nr2003::core {
// Main 00414F40.
__declspec(naked) void __cdecl begin_named_results_00414f40() {
    __asm {
        jmp initialize_named_results_00414f50
    }
}

// Main 00414F50.
__declspec(naked) void __cdecl initialize_named_results_00414f50() {
    __asm {
        mov	eax, offset startup_named_source_00798a78 + 042h
        mov	edx, 01ah
        mov	ecx, offset network::value_table_006eccf0
    branch_00414f5f:
        mov	dword ptr [eax - 0ch], ecx
        mov	dword ptr [eax], ecx
        mov	dword ptr [eax + 0ch], ecx
        mov	dword ptr [eax + 018h], ecx
        mov	dword ptr [eax - 042h], offset network::named_table_006ecd38
        add	eax, 0247h
        dec	edx
        jne branch_00414f5f
        ret
    }
}

}
