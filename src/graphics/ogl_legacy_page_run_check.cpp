#include "ogl_legacy_blocks.h"
#include <cassert>
#include <cstring>

namespace nr::graphics {
void check_ogl_legacy_page_run() {
    alignas(16) std::uint8_t storage[4096 + 32];
    auto page = storage + 16;
    const auto base = reinterpret_cast<std::uintptr_t>(page);
    const auto reset = [&] {
        std::memset(storage, 0xa5, sizeof storage);
        std::memset(page, 0, 4096);
        ogl_heap_field<std::uintptr_t>(page, 0) = base + 8;
        ogl_heap_field<std::uint32_t>(page, 4) = 240;
        page[0xf8] = 0xff;
    };
    const auto canaries = [&] {
        for (unsigned i = 0; i < 16; ++i) {
            assert(storage[i] == 0xa5);
            assert(storage[4096 + 16 + i] == 0xa5);
        }
        assert(page[0xf8] == 0xff);
    };
    reset();
    assert(allocate_ogl_legacy_page_100613a5(page, 240, 16) == page + 256);
    assert(ogl_heap_field<std::uintptr_t>(page, 0) == base + 24);
    assert(ogl_heap_field<std::uint32_t>(page, 4) == 224 && page[8] == 16);
    canaries();

    reset();
    assert(allocate_ogl_legacy_page_100613a5(page, 240, 240) == page + 256);
    assert(ogl_heap_field<std::uintptr_t>(page, 0) == base + 8);
    assert(ogl_heap_field<std::uint32_t>(page, 4) == 0 && page[8] == 240);
    std::uint8_t saved[4096];
    std::memcpy(saved, page, sizeof saved);
    assert(allocate_ogl_legacy_page_100613a5(page, 0, 1) == nullptr);
    assert(std::memcmp(saved, page, sizeof saved) == 0);
    canaries();

    reset();
    ogl_heap_field<std::uintptr_t>(page, 0) = base + 16;
    ogl_heap_field<std::uint32_t>(page, 4) = 1;
    page[17] = 1;
    assert(allocate_ogl_legacy_page_100613a5(page, 239, 4) == page + 416);
    assert(ogl_heap_field<std::uintptr_t>(page, 0) == base + 22);
    assert(ogl_heap_field<std::uint32_t>(page, 4) == 226 && page[18] == 4);
    canaries();

    reset();
    ogl_heap_field<std::uintptr_t>(page, 0) = base + 0xf0;
    ogl_heap_field<std::uint32_t>(page, 4) = 1;
    page[16] = 224;
    page[0xf1] = 7;
    assert(allocate_ogl_legacy_page_100613a5(page, 9, 8) == page + 256);
    assert(ogl_heap_field<std::uintptr_t>(page, 0) == base + 16);
    assert(ogl_heap_field<std::uint32_t>(page, 4) == 0 && page[8] == 8);
    canaries();
}
}
