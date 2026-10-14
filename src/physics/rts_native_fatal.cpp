#include "rts_profile_native_error.h"

using nr::physics::rts_profile_crt_fatal_10017da5;

extern "C" __declspec(naked) std::int32_t __cdecl rts_profile_purecall_10016732() {
    // rts.dll 0x10016732, 9 bytes. Native error 25 uses the real fatal path.
    __asm {
        PUSH 25
        CALL rts_profile_crt_fatal_10017da5
        POP ECX
        RET
    }
}

namespace nr::physics {

// rts.dll 0x10017da5, 48 bytes (_amsg_exit).
void __cdecl rts_profile_crt_fatal_10017da5(std::int32_t error) {
    if (rts_error_mode_10058b54 == 1 ||
        (rts_error_mode_10058b54 == 0 && rts_application_type_10058b58 == 1)) {
        rts_FF_MSGBANNER();
    }
    rts_NMSG_WRITE(error);
    rts_error_exit_1002c600(255);
    // The original indirect call has no return continuation.
    __assume(0);
}

// rts.dll 0x1001c83d, 57 bytes (_FF_MSGBANNER).
void __cdecl rts_FF_MSGBANNER() {
    if (rts_error_mode_10058b54 == 1 ||
        (rts_error_mode_10058b54 == 0 && rts_application_type_10058b58 == 1)) {
        rts_NMSG_WRITE(252);
        if (rts_error_banner_callback_10058d48 != nullptr) {
            rts_error_banner_callback_10058d48();
        }
        rts_NMSG_WRITE(255);
    }
}

}
