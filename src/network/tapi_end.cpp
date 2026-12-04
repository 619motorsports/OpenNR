#include "tapi_lifecycle.h"

namespace nr2003::core {

using namespace nr2003::network;

// Main 005C8770..005C87A2. Clear both live fields after shutdown.
__declspec(noinline) void __cdecl end_005c8770() {
    const auto disabled = *static_cast<const volatile std::uint8_t*>(&tapi_disabled_00f575ac);
    if (disabled != 0) return;
    const auto initialized = *static_cast<const volatile std::uint8_t*>(&tapi_initialized_00f57599);
    if (initialized != 1) return;
    const auto application = *static_cast<const volatile std::uint32_t*>(&tapi_application_00f5759c);
    if (application != 0) {
        tapi_shutdown_006c2325(application);
        *static_cast<volatile std::uint32_t*>(&tapi_application_00f5759c) = 0;
    }
    *static_cast<volatile std::uint8_t*>(&tapi_initialized_00f57599) = 0;
}

}
