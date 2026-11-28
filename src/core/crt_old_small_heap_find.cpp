#include "crt_old_small_heap.h"

#pragma runtime_checks("", off)
namespace nr2003::core {

// Main 006D247E..006D24D4. The first output can overwrite the second output's home.
__declspec(noinline) void* __cdecl crt_old_small_heap_find_006d247e(
    void* allocation, void** volatile region_output, void** volatile page_output) {
    using Word = std::uint32_t;
    const Word value = reinterpret_cast<Word>(allocation);
    const Word head = reinterpret_cast<Word>(&crt_old_small_header_0075db18);
    Word cursor = head;
    for (;;) {
        auto* const header = reinterpret_cast<const volatile CrtOldSmallHeader*>(cursor);
        const Word reservation = reinterpret_cast<Word>(header->reservation);
        if (value > reservation && value < reinterpret_cast<Word>(header->end)) break;
        cursor = reinterpret_cast<Word>(header->next);
        if (cursor == head) return nullptr;
    }
    if ((value & 15u) != 0 || (value & 0xfffu) < 0x100u) return nullptr;
    auto* const region_slot = static_cast<void* volatile*>(region_output);
    *region_slot = reinterpret_cast<void*>(cursor);
    auto* const page_slot = static_cast<void* volatile*>(page_output);
    const Word page = value & 0xfffff000u;
    *page_slot = reinterpret_cast<void*>(page);
    return reinterpret_cast<void*>(page + 8u + ((value - page - 0x100u) >> 4u));
}

}
#pragma runtime_checks("", restore)
