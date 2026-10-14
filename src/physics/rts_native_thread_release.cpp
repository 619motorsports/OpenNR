#include "rts_native_tls_startup.h"

namespace nr::physics {
namespace {

// Shared readable form of the six original conditional buffer-release sequences.
void free_buffer(void* thread, std::uint32_t offset) {
    auto* bytes = static_cast<std::uint8_t*>(thread);
    const auto buffer = *reinterpret_cast<void* volatile*>(bytes + offset);
    if (buffer != nullptr) rts_profile_crt_free_1001a9b6(buffer);
}

}

// rts.dll 0x1001c0d9, 160 bytes (_freeptd). The original skips release when its TLS index is invalid.
void __cdecl rts_freeptd(void* thread) {
    const auto index = rts_profile_tls_index_1002ce88;
    if (index == TLS_OUT_OF_INDEXES) return;
    if (thread == nullptr) thread = TlsGetValue(index);
    if (thread != nullptr) {
        free_buffer(thread, 0x24);
        free_buffer(thread, 0x28);
        free_buffer(thread, 0x30);
        free_buffer(thread, 0x38);
        free_buffer(thread, 0x40);
        free_buffer(thread, 0x44);
        const auto actions = *reinterpret_cast<void* volatile*>(static_cast<std::uint8_t*>(thread) + 0x50);
        if (actions != rts_XcptActTab) rts_profile_crt_free_1001a9b6(actions);
        rts_profile_crt_free_1001a9b6(thread);
    }
    // The native frees can change the canonical index; the original reloads it here.
    TlsSetValue(rts_profile_tls_index_1002ce88, nullptr);
}

}
