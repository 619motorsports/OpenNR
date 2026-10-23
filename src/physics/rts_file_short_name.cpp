#include "rts_file_short_name.h"

namespace nr::physics {
// RTS 10006A70, 9 bytes. The original public file word survives the virtual tail.
__declspec(naked) const char* __cdecl rts_file_short_name_10006a70(void*) {
    __asm {
        mov ecx, dword ptr [esp + 4]
        mov eax, dword ptr [ecx]
        jmp dword ptr [eax + 30h]
    }
}
}
