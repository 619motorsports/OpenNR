#include "socket_service.h"

namespace nr2003 {
namespace network {

std::int32_t task_rate_override_00755a18{};
std::int32_t task_rate_value_007559b4{};

// Main 005F7C50..005F7C63: taskGetRate.
std::int32_t __cdecl task_rate_005f7c50() {
    if (static_cast<const volatile std::int32_t&>(task_rate_override_00755a18) != 0)
        return 36;
    return static_cast<const volatile std::int32_t&>(task_rate_value_007559b4);
}

}
}
