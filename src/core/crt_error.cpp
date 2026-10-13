#include "crt_error.h"

namespace nr2003::core {

std::int32_t crt_error_mode_00f9f1f8 = 0;
std::int32_t crt_application_type_0075cc24 = 2;
ExitFunction crt_banner_callback_00f9f4cc = nullptr;
void (__cdecl* crt_exit_pointer_0075cc20)(std::int32_t) = crt_immediate_exit_006c7ad0;

void __cdecl crt_message_exit_006c6708(std::int32_t code) {
    if (crt_error_mode_00f9f1f8 == 1) crt_error_banner_006d102a();
    crt_error_write_006d1063(code);
    crt_exit_pointer_0075cc20(255);
}

void __cdecl crt_error_banner_006d102a() {
    if (crt_error_mode_00f9f1f8 == 1 ||
        (crt_error_mode_00f9f1f8 == 0 && crt_application_type_0075cc24 == 1)) {
        crt_error_write_006d1063(252);
        if (crt_banner_callback_00f9f4cc) crt_banner_callback_00f9f4cc();
        crt_error_write_006d1063(255);
    }
}

void __cdecl crt_immediate_exit_006c7ad0(std::int32_t code) {
    crt_finalize_exit_006c7aff(code, 1, 0);
}

}
