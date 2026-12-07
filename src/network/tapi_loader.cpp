#include "../platform/ptr32.h"
#include "tapi_loader.h"

#include <intrin.h>

namespace nr2003::network {

// Main 006BF2E8..006BF332. Publish every lookup result through the late output home.
__declspec(noinline) std::int32_t __stdcall load_tapi_function_006bf2e8(const char*, std::uintptr_t*) {
    using Word = std::uint32_t;
    auto* module_slot = reinterpret_cast<volatile Word*>(&tapi_module_00f9da04);
    Word module = *module_slot;
    if (module == 0) {
        module = nr::platform::ptr_to_u32(::LoadLibraryA(tapi_module_name_006fe80c));
        *module_slot = module;
        if (module == 0) {
            module = 0xffffffffu;
            *module_slot = module;
        }
    }
    if (module == 0xffffffffu) return static_cast<std::int32_t>(0x80000049u);
    const auto* home = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word name = home[0];
    const Word address = nr::platform::ptr_to_u32(::GetProcAddress(
        reinterpret_cast<HMODULE>(module), reinterpret_cast<const char*>(name)));
    const Word output = home[1];
    *reinterpret_cast<volatile Word*>(output) = address;
    return address == 0 ? static_cast<std::int32_t>(0x80000049u) : 0;
}

}
