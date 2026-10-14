#include "rts_profile_locale.h"

namespace nr::physics {

// rts.dll 0x100191be, complete original body.
__declspec(naked) void* __cdecl rts_profile_crt_malloc_100191be(std::uint32_t) {
    __asm {
        PUSH dword ptr [rts_profile_new_handler_mode_10058d54]
        PUSH dword ptr [ESP + 0x8]
        CALL rts_profile_allocate_retry_100191d0
        POP ECX
        POP ECX
        RET
    }
}

}
