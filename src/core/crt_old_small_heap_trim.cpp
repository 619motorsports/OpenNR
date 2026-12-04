#include "crt_old_small_heap.h"

#pragma runtime_checks("", off)
// Keep every VirtualFree target read inside the native page loop.
#pragma optimize("", off)
namespace nr2003::core {

// Main 006D23BC..006D247D. The live argument word is the remaining page budget.
__declspec(noinline) void __cdecl trim_old_small_heap_006d23bc(volatile std::int32_t budget) {
    using Word = std::uint32_t;
    auto* const head = static_cast<volatile CrtOldSmallHeader*>(&crt_old_small_header_0075db18);
    auto* cursor = head->previous;
    for (;;) {
        auto* const header = static_cast<volatile CrtOldSmallHeader*>(cursor);
        if (reinterpret_cast<Word>(header->reservation) != 0xffffffffu) {
            Word released = 0;
            Word record = reinterpret_cast<Word>(cursor) + 0x2010u;
            Word offset = 0x3ff000u;
            for (;;) {
                if (*reinterpret_cast<const volatile Word*>(record) == 240) {
                    const Word address = offset + reinterpret_cast<Word>(header->reservation);
                    if (VirtualFree(reinterpret_cast<void*>(address), 0x1000, 0x4000) != 0) {
                        const auto previous = *reinterpret_cast<const volatile Word*>(record);
                        (void)previous;
                        *reinterpret_cast<volatile Word*>(record) = 0xffffffffu;
                        auto* const empty = static_cast<volatile Word*>(&crt_old_small_empty_pages_00f9f4d0);
                        *empty = *empty - 1u;
                        const auto first = reinterpret_cast<Word>(header->commit_page);
                        if (first == 0 || first > record)
                            header->commit_page = reinterpret_cast<CrtOldSmallPage*>(record);
                        ++released;
                        const Word remaining = static_cast<Word>(budget) - 1u;
                        budget = static_cast<std::int32_t>(remaining);
                        if (remaining == 0) break;
                    }
                }
                offset -= 0x1000u;
                record -= 8u;
                if (static_cast<std::int32_t>(offset) < 0) break;
            }
            auto* const current = cursor;
            cursor = header->previous;
            if (released != 0 && *reinterpret_cast<const volatile Word*>(reinterpret_cast<Word>(current) + 0x18u) == 0xffffffffu) {
                Word count = 1;
                Word scan = reinterpret_cast<Word>(current) + 0x20u;
                while (*reinterpret_cast<const volatile Word*>(scan) == 0xffffffffu) {
                    ++count;
                    scan += 8u;
                    if (count >= 1024) break;
                }
                if (count == 1024) release_old_small_region_006d2366(current);
            }
        }
        if (cursor == head->previous) break;
        if (budget <= 0) break;
    }
}

}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
