#include "crt_stream_state.h"

namespace nr2003::core {

// NR2003.exe 0x006D2F1C through 0x006D2F49.
std::int32_t __cdecl crt_flush_stream_006d2f1c(CrtStream* stream) {
    if (crt_flush_buffer_006d2f4a(stream) != 0) return -1;
    const auto* flag_bytes = reinterpret_cast<const volatile std::uint8_t*>(&stream->flags);
    if ((flag_bytes[1] & 0x40) != 0) {
        return crt_commit_descriptor_006d7641(stream->descriptor) == 0 ? 0 : -1;
    }
    return 0;
}

}

