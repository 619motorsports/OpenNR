#include "rts_profile.h"

namespace nr::physics {

// rts.dll 0x10010340, complete original body.
__declspec(naked) nr2003::core::SeriesProfileValue** __cdecl rts_profile_deferred_head_10010340() {
    __asm {
        MOV EAX,offset rts_deferred_profile_head_1004ce70
        RET
    }
}

}
