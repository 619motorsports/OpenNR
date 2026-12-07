#include "../platform/ptr32.h"
#include "crt_old_small_heap.h"

#pragma runtime_checks("", off)
namespace nr2003::core {

// Main 006D2222..006D2365. Cache reservation calls; retain live list and page-bound reads.
__declspec(noinline) CrtOldSmallHeader* __cdecl create_old_small_region_006d2222() {
    using Word = std::uint32_t;
    auto* const raw_head = &crt_old_small_header_0075db18;
    auto* const head = static_cast<volatile CrtOldSmallHeader*>(raw_head);
    auto* storage = raw_head;
    if (nr::platform::ptr_to_u32(head->reservation) != 0xffffffffu) {
        const auto handle = *static_cast<HANDLE const volatile*>(&crt_heap_handle_00faeb68);
        storage = static_cast<CrtOldSmallHeader*>(HeapAlloc(handle, 0, 0x2020));
        if (storage == nullptr) return nullptr;
    }
    auto* const volatile reserve_api = &VirtualAlloc;
    const Word reserved = nr::platform::ptr_to_u32(reserve_api(nullptr, 0x400000, 0x2000, 4));
    if (reserved != 0) {
        const auto committed = reserve_api(reinterpret_cast<void*>(reserved), 0x10000, 0x1000, 4);
        if (committed != nullptr) {
            auto* const header = static_cast<volatile CrtOldSmallHeader*>(storage);
            if (storage == raw_head) {
                if (head->next == nullptr) head->next = raw_head;
                if (head->previous == nullptr) head->previous = raw_head;
            } else {
                header->next = raw_head;
                header->previous = head->previous;
                head->previous = storage;
                static_cast<volatile CrtOldSmallHeader*>(header->previous)->next = storage;
            }
            header->end = reinterpret_cast<std::uint8_t*>(reserved + 0x400000u);
            header->commit_page = reinterpret_cast<CrtOldSmallPage*>(nr::platform::ptr_to_u32(storage) + 0x98u);
            header->reservation = reinterpret_cast<std::uint8_t*>(reserved);
            header->current_page = reinterpret_cast<CrtOldSmallPage*>(nr::platform::ptr_to_u32(storage) + 0x18u);
            for (Word index = 0; index < 1024; ++index) {
                header->pages[index].free_units = index < 16 ? 240 : -1;
                header->pages[index].largest_free = 241;
            }
            crt_fill_006d5d40(reinterpret_cast<void*>(reserved), 0, 0x10000);
            Word page = reserved;
            for (;;) {
                const Word current = nr::platform::ptr_to_u32(header->reservation);
                if (page >= current + 0x10000u) break;
                auto* const marker = reinterpret_cast<volatile std::uint8_t*>(page + 0xf8u);
                const auto previous = *marker;
                (void)previous;
                *marker = 0xff;
                *reinterpret_cast<volatile Word*>(page) = page + 8u;
                *reinterpret_cast<volatile Word*>(page + 4u) = 240;
                page += 0x1000u;
            }
            return storage;
        }
        VirtualFree(reinterpret_cast<void*>(reserved), 0, 0x8000);
    }
    if (storage != raw_head) {
        const auto handle = *static_cast<HANDLE const volatile*>(&crt_heap_handle_00faeb68);
        HeapFree(handle, 0, storage);
    }
    return nullptr;
}

}
#pragma runtime_checks("", restore)
