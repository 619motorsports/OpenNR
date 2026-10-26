#include "socket_lifecycle.h"

namespace nr2003::network {

// Main 005C6EC0..005C6ECD uses a signed positive count comparison.
__declspec(noinline) bool __cdecl socket_list_open_005c6ec0() {
    return *static_cast<const volatile std::int32_t*>(&socket_count_00f48b58) > 0;
}

}
