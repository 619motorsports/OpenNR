#include "session_protected_double.h"

namespace nr2003::network {
ProtectedPool protected_double_pool_00f6f108{};
alignas(4) std::uint8_t protected_double_storage_00f6f118[0x1800]{};
std::uint32_t protected_double_mask_00f72120[2]{};
std::uint8_t protected_double_ready_00f7212b{};
std::uint32_t protected_double_selector_00c067d8{};
}
