#include "../platform/ptr32.h"
#include "crt_descriptor_state.h"
#include <intrin.h>

#pragma runtime_checks("", off)
namespace nr2003::core {

// Main 006D7641, 147 bytes. Reload the block after locking and retain the original error order.
__declspec(noinline) std::int32_t __cdecl crt_commit_descriptor_006d7641(std::int32_t) {
    using Word = std::uint32_t;
    const auto value = *(reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1);
    if (value >= static_cast<const volatile Word&>(crt_descriptor_count_00faec80)) {
        *static_cast<volatile std::int32_t*>(thread_errno_006d0586()) = 9;
        return -1;
    }
    const auto block = (value >> 5) | ((value & 0x80000000u) ? 0xf8000000u : 0u);
    const auto slot = nr::platform::ptr_to_u32(crt_descriptor_blocks_00faeb80) + block * 4u;
    const auto offset = (value & 31u) * 36u + 4u;
    const auto first = *reinterpret_cast<const volatile Word*>(slot);
    if ((*reinterpret_cast<const volatile std::uint8_t*>(first + offset) & 1u) == 0) {
        *static_cast<volatile std::int32_t*>(thread_errno_006d0586()) = 9;
        return -1;
    }
    const auto descriptor = static_cast<std::int32_t>(value);
    crt_lock_descriptor_006d7d28(descriptor);
    std::int32_t result = -1;
    const auto current = *reinterpret_cast<const volatile Word*>(slot);
    if ((*reinterpret_cast<const volatile std::uint8_t*>(current + offset) & 1u) != 0) {
        const auto handle = crt_descriptor_handle_006d7c3f(descriptor);
        const DWORD error = FlushFileBuffers(handle) != 0 ? 0u : GetLastError();
        if (error == 0) result = 0;
        else *static_cast<volatile DWORD*>(thread_dos_errno_006d058f()) = error;
    }
    if (result != 0) *static_cast<volatile std::int32_t*>(thread_errno_006d0586()) = 9;
    crt_unlock_descriptor_006d7d87(descriptor);
    return result;
}

}

#pragma runtime_checks("", restore)
