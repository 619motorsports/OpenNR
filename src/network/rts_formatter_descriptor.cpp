#include "rts_message_format.h"
#include "physics/rts_native_lowio.h"

namespace nr2003::network {
using namespace nr::physics;

// rts.dll 1001CC9F, 41 bytes. The native result is zero or the full DWORD 0x40.
std::uint32_t __cdecl rts_descriptor_terminal_1001cc9f(std::uint32_t descriptor) {
    if (descriptor >= rts_lowio_limit_10059360)
        return 0;
    return rts_lowio_entry(descriptor)->flags & 0x40u;
}

// rts.dll 1001AFF2, 101 bytes. Save the complete seek result across the actual unlock.
std::int32_t __cdecl rts_seek_descriptor_1001aff2(
    std::uint32_t descriptor, std::int32_t distance, std::uint32_t origin) {
    if (descriptor < rts_lowio_limit_10059360 && (rts_lowio_entry(descriptor)->flags & 1) != 0) {
        rts_lock_handle_1001fba3(descriptor);
        const auto current_origin = *reinterpret_cast<volatile std::uint32_t*>(&origin);
        const auto current_distance = *reinterpret_cast<volatile std::int32_t*>(&distance);
        const auto result = rts_lseek_lk_1001b057(descriptor, current_distance, current_origin);
        rts_unlock_handle_1001fc02(descriptor);
        return result;
    }
    *rts_errno() = 9;
    *reinterpret_cast<volatile std::uint32_t*>(rts_doserrno()) &= 0;
    return -1;
}

}
