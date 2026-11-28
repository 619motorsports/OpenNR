#include "crt_old_small_heap.h"

#pragma runtime_checks("", off)
namespace nr2003::core {

// Main 006D251A..006D2721. Keep the captured size across callbacks except at native argument reloads.
__declspec(noinline) void* __cdecl crt_old_small_heap_allocate_006d251a(std::uint32_t volatile requested) {
    return legacy_crt::allocate_old_small_pages(requested, crt_old_small_header_0075db18,
        crt_old_small_cursor_0075fb38, create_old_small_region_006d2222,
        [](void* page, std::uint32_t size) { crt_fill_006d5d40(page, static_cast<std::int32_t>(size), 0); });
}

}
#pragma runtime_checks("", restore)
