#include "crt_descriptor_state.h"
#include <intrin.h>

#pragma runtime_checks("", off)
namespace nr2003::core {

// Main 006D42D5, 93 bytes. The open test precedes locking and is not repeated here.
__declspec(noinline) std::int32_t __cdecl crt_close_descriptor_006d42d5(std::int32_t) {
    using Word = std::uint32_t;
    const auto value = *(reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1);
    if (value < static_cast<const volatile Word&>(crt_descriptor_count_00faec80)) {
        const auto block = (value >> 5) | ((value & 0x80000000u) ? 0xf8000000u : 0u);
        const auto slot = reinterpret_cast<Word>(crt_descriptor_blocks_00faeb80) + block * 4u;
        const auto record = *reinterpret_cast<const volatile Word*>(slot) + (value & 31u) * 36u;
        if ((*reinterpret_cast<const volatile std::uint8_t*>(record + 4u) & 1u) != 0) {
            const auto descriptor = static_cast<std::int32_t>(value);
            crt_lock_descriptor_006d7d28(descriptor);
            // Keep the real argument packet when the locked body is visible here.
            using Close = std::int32_t (__cdecl*)(std::int32_t);
            Close volatile close = &crt_close_descriptor_locked_006d4332;
            const auto result = close(descriptor);
            crt_unlock_descriptor_006d7d87(descriptor);
            return result;
        }
    }
    *static_cast<volatile std::int32_t*>(thread_errno_006d0586()) = 9;
    *static_cast<volatile DWORD*>(thread_dos_errno_006d058f()) &= 0u;
    return -1;
}

// Main 006D4332, 131 bytes. Handle queries and the final block load remain live across callbacks.
__declspec(noinline) std::int32_t __cdecl crt_close_descriptor_locked_006d4332(std::int32_t) {
    using Word = std::uint32_t;
    const auto value = *(reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1);
    const auto descriptor = static_cast<std::int32_t>(value);
    DWORD error = 0;
    if (crt_descriptor_handle_006d7c3f(descriptor) != INVALID_HANDLE_VALUE) {
        bool shared = false;
        if (value == 1u || value == 2u) {
            const auto second = crt_descriptor_handle_006d7c3f(2);
            shared = crt_descriptor_handle_006d7c3f(1) == second;
        }
        if (!shared) {
            const auto handle = crt_descriptor_handle_006d7c3f(descriptor);
            if (CloseHandle(handle) == 0) error = GetLastError();
        }
    }
    crt_clear_descriptor_handle_006d7bc0(descriptor);
    const auto block = (value >> 5) | ((value & 0x80000000u) ? 0xf8000000u : 0u);
    const auto slot = reinterpret_cast<Word>(crt_descriptor_blocks_00faeb80) + block * 4u;
    const auto record = *reinterpret_cast<const volatile Word*>(slot) + (value & 31u) * 36u;
    *reinterpret_cast<volatile std::uint8_t*>(record + 4u) &= 0u;
    if (error == 0) return 0;
    map_thread_error_006d0513(error);
    return -1;
}

}

#pragma runtime_checks("", restore)
