#include "../platform/ptr32.h"
#include "crt_descriptor_state.h"
#include <intrin.h>

#pragma runtime_checks("", off)
namespace nr2003::core {

// Main 006D475F, 115 bytes. Read origin before distance, only after the handle query succeeds.
__declspec(noinline) DWORD __cdecl crt_seek_descriptor_locked_006d475f(std::int32_t, LONG, DWORD) {
    using Word = std::uint32_t;
    const auto* homes = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const auto value = homes[0];
    const auto handle = crt_descriptor_handle_006d7c3f(static_cast<std::int32_t>(value));
    if (handle == INVALID_HANDLE_VALUE) {
        *static_cast<volatile std::int32_t*>(thread_errno_006d0586()) = 9;
        return 0xffffffffu;
    }
    const auto origin = homes[2];
    const auto distance = homes[1];
    const DWORD position = SetFilePointer(handle, static_cast<LONG>(distance), nullptr, origin);
    const DWORD error = position == 0xffffffffu ? GetLastError() : 0u;
    if (error != 0) {
        map_thread_error_006d0513(error);
        return 0xffffffffu;
    }
    const auto block = (value >> 5) | ((value & 0x80000000u) ? 0xf8000000u : 0u);
    const auto slot = nr::platform::ptr_to_u32(crt_descriptor_blocks_00faeb80) + block * 4u;
    const auto current = *reinterpret_cast<const volatile Word*>(slot);
    *reinterpret_cast<volatile std::uint8_t*>(current + (value & 31u) * 36u + 4u) &= 0xfdu;
    return position;
}

}
#pragma runtime_checks("", restore)
