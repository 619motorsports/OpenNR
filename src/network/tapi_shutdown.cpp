#include "tapi_loader.h"

#include <intrin.h>

namespace nr2003::network {

// Main 006C2325..006C2363. Retain the loader status when marking its slot unavailable.
__declspec(noinline) std::int32_t __stdcall tapi_shutdown_006c2325(std::uint32_t) {
    using Word = std::uint32_t;
    auto* slot = static_cast<volatile std::uintptr_t*>(&tapi_shutdown_api_00f9dca4);
    const auto initial = *slot;
    if (initial == 0) {
        const auto status = load_tapi_function_006bf2e8(
            tapi_shutdown_name_006ff4a0, &tapi_shutdown_api_00f9dca4);
        if (status != 0) {
            const auto previous = *slot;
            *slot = previous | 0xffffffffu;
            return status;
        }
    }
    const auto target = *slot;
    if (target == 0xffffffffu) return static_cast<std::int32_t>(0x80000049u);
    const auto* home = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word application = home[0];
    using Shutdown = std::int32_t (__stdcall*)(Word);
    // Keep the indirect call from rewriting the original home for a tail jump.
    const volatile auto result = reinterpret_cast<Shutdown>(target)(application);
    return result;
}

}
