#include "rts_profile_native_error.h"

#pragma runtime_checks("", off)
#pragma optimize("gty", on)

// RTS 10016732.
extern "C" std::int32_t __cdecl rts_profile_purecall_10016732() {
    return nr::physics::rts_profile_crt_fatal_10017da5(25);
}

namespace nr::physics {
namespace {
__declspec(noinline) bool error_banner_needed() {
    const auto mode = *static_cast<volatile std::int32_t*>(&rts_error_mode_10058b54);
    return mode == 1 || (mode == 0 && *static_cast<volatile std::int32_t*>(&rts_application_type_10058b58) == 1);
}
}
// RTS 10017DA5. Keep the message word passed beside the exit code.
std::int32_t __cdecl rts_profile_crt_fatal_10017da5(std::int32_t message) {
    if (error_banner_needed()) rts_FF_MSGBANNER();
    auto pending = message;
    rts_write_message(pending);
    using ExitWithPendingWord = std::int32_t (__cdecl*)(std::int32_t, std::int32_t);
    const auto callback = reinterpret_cast<ExitWithPendingWord>(static_cast<RtsExitFunction volatile&>(rts_error_exit_1002c600));
    return callback(255, pending);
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
