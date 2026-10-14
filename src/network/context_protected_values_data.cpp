#include "context_protocol.h"

namespace nr2003::network {

// Both DWORDs occupy the original image's virtual-only zero data.
std::uint32_t protected_mask_00f72118{};
std::uint32_t protected_fault_00f7212c{};

}
