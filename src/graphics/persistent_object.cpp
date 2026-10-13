#include "renderer_clone_methods.h"

namespace nr2003::menus {

void __cdecl mem_free_005cfccc(void*);

void* persistent_object_table_006e97e4[3] = {
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(delete_persistent_object_00401d60)
};

__declspec(naked) void* __fastcall delete_persistent_object_00401d60(void*, void*, std::uint8_t) {
    __asm {
        mov al, [esp + 4]
        push esi
        mov esi, ecx
        test al, 1
        mov dword ptr [esi], offset persistent_object_table_006e97e4
        jz delete_done
        push esi
        call mem_free_005cfccc
        add esp, 4
    delete_done:
        mov eax, esi
        pop esi
        ret 4
    }
}

}
