#include "tapi_lifecycle.h"
#include "core/application.h"

#include <intrin.h>

namespace nr2003::core {

using namespace nr2003::network;

// Main 005C8730..005C8763. Capture the name before querying the instance.
__declspec(noinline) void __cdecl begin_005c8730(const char*) {
    if (*static_cast<const volatile std::uint8_t*>(&tapi_disabled_00f575ac) != 0) return;
    const auto* home = static_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    const auto* name = reinterpret_cast<const char*>(home[0]);
    const auto instance = application_instance_005f50c0();
    const auto status = tapi_initialize_006c0fd2(&tapi_application_00f5759c, instance,
        &tapi_callback_005c95e0, name, &tapi_device_count_00f575a0);
    *static_cast<volatile std::uint8_t*>(&tapi_initialized_00f57599) = status == 0;
}

}
