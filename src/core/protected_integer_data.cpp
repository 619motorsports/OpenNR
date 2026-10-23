#include "protected_integer_pool.h"

namespace nr2003::core {
// Main virtual-only zero data; neighboring pool objects bound these spans.
IntegerPool integer_pool_00f6eaf0{};
alignas(4) std::uint8_t integer_pool_storage_00f6eb08[0x600]{};
std::uint32_t integer_mask_00f7211c{};
std::uint8_t integer_pool_ready_00f72129{};
}
