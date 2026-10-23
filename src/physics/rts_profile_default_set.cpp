#include "rts_profile_default_set.h"
#include "rts_finder_lifecycle.h"

namespace nr::physics {
// RTS 10012820: 29 bytes.
__declspec(naked) RtsProfileDefaultSet* __fastcall rts_construct_default_set_10012820(RtsProfileDefaultSet*, void*) {
    __asm {
        push esi
        mov esi, ecx
        push esi
        mov dword ptr [esi + 4], 0
        mov dword ptr [esi], offset rts_default_set_table_10025424
        call rts_register_profile_defaults_10011e40
        add esp, 4
        mov eax, esi
        pop esi
        ret
    }
}

// RTS 10012840: 14 bytes.
__declspec(naked) void __fastcall rts_destroy_default_set_10012840(RtsProfileDefaultSet*, void*) {
    __asm {
        push ecx
        mov dword ptr [ecx], offset rts_default_set_table_10025424
        call rts_unregister_profile_defaults_10011e60
        pop ecx
        ret
    }
}

// RTS 10012850: 30 bytes. Test the original flag after destruction.
__declspec(naked) RtsProfileDefaultSet* __fastcall rts_delete_default_set_10012850(RtsProfileDefaultSet*, void*, std::uint8_t) {
    __asm {
        push esi
        mov esi, ecx
        call rts_destroy_default_set_10012840
        test byte ptr [esp + 8], 1
        jz finished
        push esi
        call rts_notrack_delete_10001830
        add esp, 4
    finished:
        mov eax, esi
        pop esi
        ret 4
    }
}
}
