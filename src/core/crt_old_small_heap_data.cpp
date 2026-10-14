#include "crt_old_small_heap.h"

namespace nr2003::core {

CrtOldSmallHeader crt_old_small_header_0075db18 = {
    &crt_old_small_header_0075db18, &crt_old_small_header_0075db18,
    &crt_old_small_header_0075db18.pages[0], &crt_old_small_header_0075db18.pages[0],
    reinterpret_cast<std::uint8_t*>(0xFFFFFFFFU), reinterpret_cast<std::uint8_t*>(0xFFFFFFFFU),
    {{0xF0, 0xF1}}
};
CrtOldSmallHeader* crt_old_small_cursor_0075fb38 = &crt_old_small_header_0075db18;
std::uint32_t crt_old_small_empty_pages_00f9f4d0{};

}
