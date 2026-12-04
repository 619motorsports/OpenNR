#include "crt_heap.h"

namespace nr2003::core {

std::int32_t __cdecl crt_call_new_handler_006d2a77(std::uint32_t size) {
    const auto handler = crt_new_handler_00f9f4d8;
    return handler && handler(size) != 0 ? 1 : 0;
}

}
