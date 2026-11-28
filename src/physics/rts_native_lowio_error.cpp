#include "rts_native_lowio.h"

namespace nr::physics {


// rts.dll 0x1001a931, 115 bytes (_dosmaperr). The duplicate error-six entry stays in place.
void __cdecl rts_dosmaperr(std::uint32_t error) {
    *rts_doserrno() = error;
    for (std::uint32_t index = 0; index < 45; ++index) {
        if (error == rts_os_error_map_1002cba0[index].os_error) {
            auto* slot = rts_errno();
            const auto mapped = rts_os_error_map_1002cba0[index].c_error;
            *slot = mapped;
            return;
        }
    }
    if (error >= 19 && error <= 36) *rts_errno() = 13;
    else if (error >= 188 && error <= 202) *rts_errno() = 8;
    else *rts_errno() = 22;
}

}
