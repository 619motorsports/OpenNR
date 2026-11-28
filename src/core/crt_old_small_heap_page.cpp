#include "crt_old_small_heap.h"

#pragma runtime_checks("", off)
namespace nr2003::core {

// Main 006D2722..006D2845. The original arguments also hold the live limit and remaining units.
__declspec(noinline) void* __cdecl allocate_old_small_page_006d2722(
    void* volatile input, std::uint32_t volatile remaining, std::uint32_t volatile requested) {
    using Word = std::uint32_t;
    const Word page = reinterpret_cast<Word>(input);
    const Word size = requested;
    auto* const cursor = reinterpret_cast<volatile Word*>(page);
    auto* const free_run = reinterpret_cast<volatile Word*>(page + 4u);
    const Word available = *free_run;
    const Word first = *cursor;
    const Word limit = page + 0xf8u;
    input = reinterpret_cast<void*>(limit);
    if (available >= size) {
        *reinterpret_cast<volatile std::uint8_t*>(first) = static_cast<std::uint8_t>(size);
        if (first + size < limit) {
            *cursor = *cursor + size;
            *free_run = *free_run - size;
        } else {
            const Word previous = *free_run;
            (void)previous;
            *free_run = 0;
            *cursor = page + 8u;
        }
        return reinterpret_cast<void*>(((first + 8u) << 4u) - page * 15u);
    }
    Word position = first;
    const Word after_run = available + first;
    if (*reinterpret_cast<const volatile std::uint8_t*>(after_run) != 0) position = after_run;
    Word length = 0;
    if (position + size < limit) {
        do {
            const auto tag = *reinterpret_cast<const volatile std::uint8_t*>(position);
            if (tag == 0) {
                Word scan = position + 1u;
                length = 1;
                while (*reinterpret_cast<const volatile std::uint8_t*>(scan) == 0) { ++scan; ++length; }
                if (length >= size) goto allocate_run;
                if (position == first) *free_run = length;
                else {
                    remaining = remaining - length;
                    if (remaining < size) return nullptr;
                }
                position = scan;
            } else position += tag;
        } while (position + size < reinterpret_cast<Word>(input));
    }
    position = page + 8u;
    for (;;) {
        if (position >= first || position + size >= reinterpret_cast<Word>(input)) return nullptr;
        const auto tag = *reinterpret_cast<const volatile std::uint8_t*>(position);
        if (tag == 0) {
            Word scan = position + 1u;
            length = 1;
            while (*reinterpret_cast<const volatile std::uint8_t*>(scan) == 0) { ++scan; ++length; }
            if (length >= size) break;
            remaining = remaining - length;
            if (remaining < size) return nullptr;
            position = scan;
        } else position += tag;
    }
allocate_run:
    const Word next = position + size;
    if (next < reinterpret_cast<Word>(input)) {
        *cursor = next;
        *free_run = length - size;
    } else {
        const Word previous = *free_run;
        (void)previous;
        *free_run = 0;
        *cursor = page + 8u;
    }
    *reinterpret_cast<volatile std::uint8_t*>(position) = static_cast<std::uint8_t>(size);
    return reinterpret_cast<void*>(((position + 8u) << 4u) - page * 15u);
}

}
#pragma runtime_checks("", restore)
