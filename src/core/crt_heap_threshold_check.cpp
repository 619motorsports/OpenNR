#include "crt_small_heap.h"

#include <cassert>

namespace nr2003::core {

void check_crt_heap_threshold() {
    const auto last_error = GetLastError();
    const auto mode = crt_heap_mode_00faeb6c;
    const auto threshold = crt_small_heap_threshold_00faeb64;
    const auto old_threshold = crt_old_small_heap_threshold_0075fb3c;
    const auto heap = crt_heap_handle_00faeb68;
    const auto capacity = crt_small_capacity_00faeb48;
    const auto count = crt_small_count_00faeb5c;
    const auto headers = crt_small_headers_00faeb60;
    const auto cursor = crt_small_cursor_00faeb50;
    const auto deferred = crt_small_deferred_00faeb58;
    std::uint32_t version = 0xffffffff;
    crt_module_linker_version_006d0db0(&version);
    const auto* image = reinterpret_cast<const std::uint8_t*>(GetModuleHandleA(nullptr));
    const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(image);
    const auto* pe = reinterpret_cast<const IMAGE_NT_HEADERS32*>(image + dos->e_lfanew);
    assert(version == (pe->OptionalHeader.MajorLinkerVersion | (pe->OptionalHeader.MinorLinkerVersion << 8)));
    assert((version & 0xff) >= 6);
    const std::uint32_t requests[] = {0, 1, 15, 16, 17, 0x3f8, 0x3f9, 0x780, 0x781, 0xfffffff0, 0xfffffff1, 0xffffffff};
    for (const auto request : requests) {
        crt_heap_mode_00faeb6c = 3;
        crt_small_heap_threshold_00faeb64 = 0x1234;
        const bool valid = request <= 0x3f8;
        assert(crt_set_small_heap_threshold_006d1206(request) == (valid ? 1 : 0));
        assert(crt_small_heap_threshold_00faeb64 == (valid ? request : 0x1234));
        crt_heap_mode_00faeb6c = 2;
        crt_old_small_heap_threshold_0075fb3c = 0x5678;
        const auto rounded = (request + 15u) & ~15u;
        const bool old_valid = rounded <= 0x780;
        assert(crt_set_small_heap_threshold_006d1206(request) == (old_valid ? 1 : 0));
        assert(crt_old_small_heap_threshold_0075fb3c == (old_valid ? rounded : 0x5678));
    }
    const std::int32_t invalid_modes[] = {0, 4, -1};
    for (const auto invalid_mode : invalid_modes) {
        crt_heap_mode_00faeb6c = invalid_mode;
        assert(crt_set_small_heap_threshold_006d1206(1) == 0);
        assert(crt_heap_mode_00faeb6c == invalid_mode);
    }
    crt_heap_mode_00faeb6c = 1;
    assert(crt_set_small_heap_threshold_006d1206(0) == 0);
    assert(crt_set_small_heap_threshold_006d1206(0x3f9) == 0);
    crt_heap_handle_00faeb68 = HeapCreate(0, 0x1000, 0);
    assert(crt_heap_handle_00faeb68);
    assert(crt_set_small_heap_threshold_006d1206(0x3f8) == 1);
    assert(crt_heap_mode_00faeb6c == 3 && crt_small_heap_threshold_00faeb64 == 0x3f8);
    assert(crt_small_capacity_00faeb48 == 16 && crt_small_count_00faeb5c == 0);
    assert(crt_small_headers_00faeb60 && crt_small_cursor_00faeb50 == crt_small_headers_00faeb60);
    assert(crt_small_deferred_00faeb58 == nullptr);
    assert(HeapFree(crt_heap_handle_00faeb68, 0, crt_small_headers_00faeb60));
    assert(HeapDestroy(crt_heap_handle_00faeb68));
    crt_heap_mode_00faeb6c = mode;
    crt_small_heap_threshold_00faeb64 = threshold;
    crt_old_small_heap_threshold_0075fb3c = old_threshold;
    crt_heap_handle_00faeb68 = heap;
    crt_small_capacity_00faeb48 = capacity;
    crt_small_count_00faeb5c = count;
    crt_small_headers_00faeb60 = headers;
    crt_small_cursor_00faeb50 = cursor;
    crt_small_deferred_00faeb58 = deferred;
    SetLastError(last_error);
}

}
