#include "crt_descriptor_state.h"

#pragma runtime_checks("", off)
namespace nr2003::core {

// Main 006C8C99..006C8CC9. Retain the original byte test and full-word clear.
__declspec(noinline) std::int32_t __cdecl crt_close_stream_006c8c99(CrtStream* stream) {
    const auto address = reinterpret_cast<std::uint32_t>(stream);
    if ((*reinterpret_cast<const volatile std::uint8_t*>(address + 12u) & 0x40u) != 0) {
        *reinterpret_cast<volatile std::uint32_t*>(address + 12u) &= 0u;
        return -1;
    }
    auto* const captured = reinterpret_cast<CrtStream*>(address);
    crt_lock_stream_006c7c8c(captured);
    const auto result = crt_close_stream_locked_006c8cca(captured);
    crt_unlock_stream_006c7cde(captured);
    return result;
}

// Main 006C8CCA..006C8D15. Descriptor failure retains the auxiliary allocation.
__declspec(noinline) std::int32_t __cdecl crt_close_stream_locked_006c8cca(CrtStream* stream) {
    const auto address = reinterpret_cast<std::uint32_t>(stream);
    std::int32_t result = -1;
    if ((*reinterpret_cast<const volatile std::uint8_t*>(address + 12u) & 0x83u) != 0) {
        auto* const captured = reinterpret_cast<CrtStream*>(address);
        result = crt_flush_buffer_006d2f4a(captured);
        crt_free_stream_buffer_006d43b5(captured);
        const auto descriptor = *reinterpret_cast<const volatile std::int32_t*>(address + 16u);
        if (crt_close_descriptor_006d42d5(descriptor) < 0) result = -1;
        else {
            const auto allocation = *reinterpret_cast<const volatile std::uint32_t*>(address + 28u);
            if (allocation != 0) {
                crt_free_006c6751(reinterpret_cast<void*>(allocation));
                *reinterpret_cast<volatile std::uint32_t*>(address + 28u) &= 0u;
            }
        }
    }
    *reinterpret_cast<volatile std::uint32_t*>(address + 12u) &= 0u;
    return result;
}

}
#pragma runtime_checks("", restore)
