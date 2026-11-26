#include "crt_old_small_heap.h"

#include <cassert>

namespace nr2003::core {

void check_crt_old_small_heap_data() {
    auto& header = crt_old_small_header_0075db18;
    assert(header.next == &header && header.previous == &header);
    assert(header.current_page == header.pages && header.commit_page == header.pages);
    assert(reinterpret_cast<std::uintptr_t>(header.reservation) == 0xFFFFFFFFU);
    assert(header.reservation == header.end && crt_old_small_cursor_0075fb38 == &header);
    assert(reinterpret_cast<const char*>(&crt_old_small_cursor_0075fb38) ==
        reinterpret_cast<const char*>(&header) + sizeof(header));
    for (unsigned i = 0; i < 1024; ++i) {
        assert(header.pages[i].free_units == (i == 0 ? 0xF0 : 0));
        assert(header.pages[i].largest_free == (i == 0 ? 0xF1 : 0));
    }
    for (auto byte : header.trailing) assert(byte == 0);
    const std::uintptr_t addresses[] = {0, 1, 0x100, 0x1000, 0x7FFFFFFF, 0xFFFFFFF0, 0xFFFFFFFF};
    for (const auto address : addresses) {
        void* owner = &header;
        void* page = &header;
        assert(crt_old_small_heap_find_006d247e(reinterpret_cast<void*>(address), &owner, &page) == nullptr);
        assert(owner == &header && page == &header);
    }
}

}
