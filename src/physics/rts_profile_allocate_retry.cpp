#include "rts_profile_locale.h"

namespace nr::physics {

// rts.dll 0x100191d0, complete original body.
__declspec(naked) void* __cdecl rts_profile_allocate_retry_100191d0(std::uint32_t, std::int32_t) {
    __asm {
        CMP dword ptr [ESP + 0x4],-0x20
        JA L100191f9
    L100191d7:
        PUSH dword ptr [ESP + 0x4]
        CALL rts_profile_allocate_heap_100191fc
        TEST EAX,EAX
        POP ECX
        JNZ L100191fb
        CMP dword ptr [ESP + 0x8],EAX
        JZ L100191fb
        PUSH dword ptr [ESP + 0x4]
        CALL rts_profile_new_handler_1001e61a
        TEST EAX,EAX
        POP ECX
        JNZ L100191d7
    L100191f9:
        XOR EAX,EAX
    L100191fb:
        RET
    }
}

}
