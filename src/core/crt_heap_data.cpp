#include "crt_heap.h"

namespace nr2003::core {

volatile std::uint32_t crt_small_heap_threshold_00faeb64{};
HANDLE crt_heap_handle_00faeb68{};
volatile std::int32_t crt_heap_mode_00faeb6c{};
std::uint32_t crt_old_small_heap_threshold_0075fb3c = 0x1E0;
volatile std::int32_t crt_new_handler_mode_00f9f4d4{};
CrtNewHandler volatile crt_new_handler_00f9f4d8{};

}
