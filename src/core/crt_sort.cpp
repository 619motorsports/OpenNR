#include "crt_sort.h"

#include <cstdint>

namespace {
using nr2003::core::CrtSortCompare;
using Byte = unsigned char;

using Address = std::uintptr_t;

const void* row_at(Address row) { return reinterpret_cast<const void*>(row); }

void swap_rows(Address first, Address second, std::size_t width) {
    if (first == second) return;
    auto* lhs = reinterpret_cast<volatile Byte*>(first);
    auto* rhs = reinterpret_cast<volatile Byte*>(second);
    for (; width != 0; --width, ++lhs, ++rhs) {
        const auto second_byte = *rhs;
        const auto first_byte = *lhs;
        *lhs = second_byte;
        *rhs = first_byte;
    }
}

void short_sort(Address low, Address high, std::size_t width, CrtSortCompare compare) {
    for (; high > low; high -= width) {
        auto greatest = low;
        for (auto row = low + width; row <= high; row += width) {
            if (compare(row_at(row), row_at(greatest)) > 0) greatest = row;
        }
        swap_rows(greatest, high, width);
    }
}

void sort_rows(Address low, Address high, std::size_t width, CrtSortCompare compare) {
    struct Range { Address low, high; };
    Range deferred[30];
    auto* pending = deferred;
    for (;;) {
        const auto count = (high - low) / width + 1;
        if (count <= 8) {
            short_sort(low, high, width, compare);
        } else {
            swap_rows(low + (count / 2) * width, low, width);
            auto left = low;
            auto right = high + width;
            for (;;) {
                do { left += width; } while (left <= high && compare(row_at(left), row_at(low)) <= 0);
                do { right -= width; } while (right > low && compare(row_at(right), row_at(low)) >= 0);
                if (right < left) break;
                swap_rows(left, right, width);
            }
            swap_rows(low, right, width);

            // The signed comparison includes the native -1 on the left byte span.
            if (static_cast<std::int32_t>(right - low - 1) < static_cast<std::int32_t>(high - left)) {
                if (left < high) *pending++ = {left, high};
                if (low + width < right) {
                    high = right - width;
                    continue;
                }
            } else {
                if (low + width < right) *pending++ = {low, right - width};
                if (left < high) {
                    low = left;
                    continue;
                }
            }
        }
        if (pending == deferred) return;
        --pending;
        low = pending->low;
        high = pending->high;
    }
}
} // namespace

// The general CRT qsort and both leaves match byte-for-byte in both images:
// Main [006C5FAD,006C617B), Server [006C5ABD,006C5C8B).
#if defined(NR2003_SERVER_FOREGROUND)
void __cdecl nr2003::server::crt_qsort_006c5abd(
#else
void __cdecl nr2003::core::crt_qsort_006c5fad(
#endif
    void* rows, std::size_t count, std::size_t width, CrtSortCompare compare) {
    if (count < 2 || width == 0) return;
    const auto low = reinterpret_cast<Address>(rows);
    sort_rows(low, low + (count - 1) * width, width, compare);
}
