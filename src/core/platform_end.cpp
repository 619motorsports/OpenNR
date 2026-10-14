#include "platform_lifecycle.h"

namespace nr2003::core {

// NR2003.exe 005D0410..005D041B.
__declspec(naked) void __cdecl end_005d0410() {
    __asm {
        mov byte ptr platform_active_00f5d4f0, 0
        jmp platform_shutdown_005d1fa0
    }
}

}
