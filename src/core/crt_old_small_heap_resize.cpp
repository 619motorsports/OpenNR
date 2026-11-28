#include "crt_heap_resize.h"
#include "crt_memory.h"

#pragma runtime_checks("", off)
namespace nr2003::core {

// Main 006D2846..006D28EE. Read the requested size again after writes that can alias its home.
__declspec(noinline) std::int32_t __cdecl resize_old_small_block_006d2846(
    CrtOldSmallHeader* volatile input, void* volatile page_input,
    void* volatile cell_input, std::uint32_t volatile requested) {
    using Word = std::uint32_t;
    const Word cell = reinterpret_cast<Word>(cell_input);
    const Word page = reinterpret_cast<Word>(page_input);
    const Word old_units = *reinterpret_cast<volatile std::uint8_t*>(cell);
    const Word header = reinterpret_cast<Word>(input);
    const Word reservation = reinterpret_cast<Word>(
        reinterpret_cast<const volatile CrtOldSmallHeader*>(header)->reservation);
    const auto index = static_cast<std::int32_t>(page - reservation) >> 12;
    const Word compared = requested;
    auto* const free_units = reinterpret_cast<volatile Word*>(header + static_cast<Word>(index) * 8u + 0x18u);
    if (old_units > compared) {
        const Word size = requested;
        *reinterpret_cast<volatile std::uint8_t*>(cell) = static_cast<std::uint8_t>(size);
        *free_units = *free_units + (old_units - size);
        *(free_units + 1) = 241;
        return 1;
    }
    if (old_units == compared) return 0;
    const Word end = cell + requested;
    if (page + 0xf8u < end) return 0;
    Word scan = cell + old_units;
    while (scan < end && *reinterpret_cast<const volatile std::uint8_t*>(scan) == 0) ++scan;
    if (scan != end) return 0;
    *reinterpret_cast<volatile std::uint8_t*>(cell) = *reinterpret_cast<const volatile std::uint8_t*>(&requested);
    auto* const current = reinterpret_cast<volatile Word*>(page);
    const Word cursor = *current;
    if (cell <= cursor && end > cursor) {
        if (end < page + 0xf8u) {
            *current = end;
            Word run = 0;
            while (*reinterpret_cast<const volatile std::uint8_t*>(end + run) == 0) ++run;
            *reinterpret_cast<volatile Word*>(page + 4u) = run;
        } else {
            auto* const run = reinterpret_cast<volatile Word*>(page + 4u);
            const Word previous = *run;
            (void)previous;
            *run = 0;
            *current = page + 8u;
        }
    }
    const Word size = requested;
    *free_units = *free_units + (old_units - size);
    return 1;
}

}
#pragma runtime_checks("", restore)
