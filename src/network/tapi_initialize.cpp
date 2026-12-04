#include "tapi_loader.h"

#include <intrin.h>

namespace nr2003::network {

// Main 006C0FD2..006C101F. Read the five original homes after resolving the API.
__declspec(noinline) std::int32_t __stdcall tapi_initialize_006c0fd2(
    std::uint32_t*, HINSTANCE, TapiCallback, const char*, std::uint32_t*) {
    using Word = std::uint32_t;
    auto* slot = static_cast<volatile std::uintptr_t*>(&tapi_initialize_api_00f9db9c);
    const auto initial = *slot;
    if (initial == 0) {
        const auto status = load_tapi_function_006bf2e8(
            tapi_initialize_name_006fef88, &tapi_initialize_api_00f9db9c);
        if (status != 0) {
            const auto previous = *slot;
            *slot = previous | 0xffffffffu;
            return status;
        }
    }
    const auto target = *slot;
    if (target == 0xffffffffu) return static_cast<std::int32_t>(0x80000049u);
    const auto* home = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word count = home[4];
    const Word name = home[3];
    const Word callback = home[2];
    const Word instance = home[1];
    const Word application = home[0];
    using Initialize = std::int32_t (__stdcall*)(Word, Word, Word, Word, Word);
    const volatile auto result = reinterpret_cast<Initialize>(target)(
        application, instance, callback, name, count);
    return result;
}

}
