#include "../platform/ptr32.h"
#include "crt_descriptor_startup.h"
#include <intrin.h>

#pragma runtime_checks("", off)
namespace nr2003::core {

// Main 006D7B44, 124 bytes. Capture the handle late, then reload the block after SetStdHandle.
__declspec(noinline) std::int32_t __cdecl assign_crt_descriptor_handle_006d7b44(std::int32_t, HANDLE) {
    using Word = std::uint32_t;
    const auto* homes = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const auto value = homes[0];
    if (value < static_cast<const volatile Word&>(crt_descriptor_count_00faec80)) {
        const auto block = (value >> 5) | ((value & 0x80000000u) ? 0xf8000000u : 0u);
        const auto slot = nr::platform::ptr_to_u32(crt_descriptor_blocks_00faeb80) + block * 4u;
        const auto offset = (value & 31u) * 36u;
        const auto record = *reinterpret_cast<const volatile Word*>(slot) + offset;
        if (*reinterpret_cast<const volatile Word*>(record) == 0xffffffffu) {
            const auto application = static_cast<const volatile std::int32_t&>(crt_application_type_0075cc24);
            const auto handle = homes[1];
            if (application == 1 && value < 3u)
                SetStdHandle(0xfffffff6u - value, reinterpret_cast<HANDLE>(handle));
            const auto current = *reinterpret_cast<const volatile Word*>(slot);
            *reinterpret_cast<volatile Word*>(current + offset) = handle;
            return 0;
        }
    }
    *static_cast<volatile std::int32_t*>(thread_errno_006d0586()) = 9;
    *static_cast<volatile DWORD*>(thread_dos_errno_006d058f()) &= 0u;
    return -1;
}

}
#pragma runtime_checks("", restore)
