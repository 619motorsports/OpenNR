#include "socket_service.h"

namespace nr2003 {
namespace network {

std::int32_t task_rate_override_00755a18{};
std::int32_t task_rate_value_007559b4{};

std::int32_t __cdecl task_rate_005f7c50() {
    return task_rate_override_00755a18 == 0 ? task_rate_value_007559b4 : 36;
}

}
}
