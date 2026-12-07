#include "../platform/ptr32.h"
#include "crt_old_small_heap.h"

#pragma runtime_checks("", off)
namespace nr2003::core {

// Main 006D24D5..006D2519. Clear the live byte before rereading the updated page count.
__declspec(noinline) void __cdecl crt_old_small_heap_free_006d24d5(void* volatile input, void* volatile page_input, void* volatile cell_input) {
    using Word = std::uint32_t;
    const Word header = nr::platform::ptr_to_u32(input);
    const Word page = nr::platform::ptr_to_u32(page_input);
    const Word reservation = nr::platform::ptr_to_u32(
        reinterpret_cast<const volatile CrtOldSmallHeader*>(header)->reservation);
    const auto index = static_cast<std::int32_t>(page - reservation) >> 12;
    const Word record = header + static_cast<Word>(index) * 8u + 0x18u;
    auto* const cell = static_cast<volatile std::uint8_t*>(cell_input);
    const auto units = *cell;
    auto* const free_units = reinterpret_cast<volatile Word*>(record);
    *free_units = *free_units + units;
    const auto previous = *cell;
    (void)previous;
    *cell = 0;
    const bool empty_page = *free_units == 240;
    *reinterpret_cast<volatile Word*>(record + 4u) = 241;
    if (!empty_page) return;
    auto* const empty = static_cast<volatile Word*>(&crt_old_small_empty_pages_00f9f4d0);
    *empty = *empty + 1u;
    if (*empty == 32) trim_old_small_heap_006d23bc(16);
}

}
#pragma runtime_checks("", restore)
