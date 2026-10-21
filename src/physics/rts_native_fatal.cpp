#include "rts_profile_native_error.h"

using nr::physics::rts_profile_crt_fatal_10017da5;
extern "C" __declspec(naked) std::int32_t __cdecl rts_profile_purecall_10016732() {
    __asm { PUSH 25 }
    __asm { CALL rts_profile_crt_fatal_10017da5 }
    __asm { POP ECX }
    __asm { RET }
}
#pragma runtime_checks("", off)
#pragma optimize("gty", on)
namespace nr::physics {
namespace {
__declspec(noinline) bool error_banner_needed() {
    const auto mode = *static_cast<volatile std::int32_t*>(&rts_error_mode_10058b54);
    return mode == 1 || (mode == 0 && *static_cast<volatile std::int32_t*>(&rts_application_type_10058b58) == 1);
}
}
// RTS 10017DA5..10017DD7, 51 bytes. Keep the pending message word and returning exit callback on the native stack.
__declspec(naked) void __cdecl rts_profile_crt_fatal_10017da5(std::int32_t) {
    __asm {
        call error_banner_needed
        test al,al
        jz no_banner
        call rts_FF_MSGBANNER
    no_banner:
        push dword ptr [esp+4]
        call rts_NMSG_WRITE
        push 255
        call dword ptr [rts_error_exit_1002c600]
        pop ecx
        pop ecx
        ret
    }
}
// RTS 1001C83D..1001C875, 57 bytes.
void __cdecl rts_FF_MSGBANNER() {
    if (error_banner_needed()) {
        rts_NMSG_WRITE(252);
        auto callback = *static_cast<volatile RtsTermFunction*>(&rts_error_banner_callback_10058d48);
        if (callback) callback();
        rts_NMSG_WRITE(255);
    }
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
