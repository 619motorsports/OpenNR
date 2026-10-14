#include "physics/track_startup.h"

namespace nr2003::core {

__declspec(naked) std::int32_t __cdecl set_failed_load_callback_005cff24(eFailedLoadReturnFlags (__cdecl*)(int)) {
    __asm { jmp fileSetFailedLoadCallback }
}

}
