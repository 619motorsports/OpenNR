#include "startup_window.h"

namespace nr2003::graphics {

// NR2003.exe 004E8E10..004E8E33; the one-slot table supplies this deleting destructor.
__declspec(naked) StartupDib* __fastcall destroy_startup_dib_004e8e10(StartupDib*, void*, std::uint32_t) {
    __asm {
        push esi
        mov esi, ecx
        mov dword ptr [esi], OFFSET startup_dib_table_006f3810
        call clear_startup_dib_005d7950
        test byte ptr [esp+8], 1
        je done
        push esi
        call startup_free_005cfccc
        add esp, 4
    done:
        mov eax, esi
        pop esi
        ret 4
    }
}

}
