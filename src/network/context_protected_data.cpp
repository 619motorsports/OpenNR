#include "context_protected.h"

namespace nr2003::network {

ProtectedPool protected_pool_00f6eafc{};
alignas(4) std::uint8_t protected_pool_storage_00f70918[0x1800]{};
std::uint8_t protected_pool_ready_00f7212a{};

}
