#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#include "crt_heap_resize.h"
#include "crt_memory.h"
#include "crt_error_text.h"
#include "crt_old_small_heap.h"

// === src/core/crt_old_small_heap_resize.cpp ===
#pragma runtime_checks("", off)
namespace nr2003::core {

// Main 006D2846..006D28EE. Read the requested size again after writes that can alias its home.
__declspec(noinline) std::int32_t __cdecl resize_old_small_block_006d2846(
    CrtOldSmallHeader* volatile input, void* volatile page_input,
    void* volatile cell_input, std::uint32_t volatile requested) {
    using Word = std::uint32_t;
    const Word cell = nr::platform::ptr_to_u32(cell_input);
    const Word page = nr::platform::ptr_to_u32(page_input);
    const Word old_units = *reinterpret_cast<volatile std::uint8_t*>(cell);
    const Word header = nr::platform::ptr_to_u32(input);
    const Word reservation = nr::platform::ptr_to_u32(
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
#pragma runtime_checks("", restore)

// === src/core/crt_old_small_heap_data.cpp ===
#pragma section(".data$00", read, write)
#pragma section(".data$01", read, write)
#pragma section(".data$02", read, write)
namespace nr2003::core {

extern "C" __declspec(allocate(".data$00")) CrtErrorRecord crt_error_table_0075da88[18] = {
    {2, crt_error_text_00700280},
    {8, crt_error_text_00700254},
    {9, crt_error_text_00700228},
    {10, crt_error_text_00700204},
    {16, crt_error_text_007001d8},
    {17, crt_error_text_007001a8},
    {18, crt_error_text_00700184},
    {19, crt_error_text_00700158},
    {24, crt_error_text_00700120},
    {25, crt_error_text_007000f8},
    {26, crt_error_text_007000c0},
    {27, crt_error_text_00700088},
    {28, crt_error_text_00700060},
    {120, crt_error_text_00700050},
    {121, crt_error_text_00700040},
    {122, crt_error_text_00700030},
    {252, crt_error_text_00758d60},
    {255, crt_error_text_00700020},
};
NR_ASSERT_LAYOUT_32((sizeof(crt_error_table_0075da88) == 0x90), "");

__declspec(allocate(".data$01")) CrtOldSmallHeader crt_old_small_header_0075db18{
    &crt_old_small_header_0075db18,
    &crt_old_small_header_0075db18,
    crt_old_small_header_0075db18.pages,
    crt_old_small_header_0075db18.pages,
    reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(0xFFFFFFFFu)),
    reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(0xFFFFFFFFu)),
    {{0xF0, 0xF1}},
};

__declspec(allocate(".data$02")) CrtOldSmallHeader* crt_old_small_cursor_0075fb38 =
    &crt_old_small_header_0075db18;

}

// === src/core/crt_old_small_heap_release.cpp ===
#pragma runtime_checks("", off)
namespace nr2003::core {

// Main 006D2366..006D23BB. Reload links after writes can alias either neighbor.
__declspec(noinline) void __cdecl release_old_small_region_006d2366(CrtOldSmallHeader* input) {
    auto* const storage = input;
    auto* const header = static_cast<volatile CrtOldSmallHeader*>(storage);
    const auto reservation = header->reservation;
    VirtualFree(reservation, 0, 0x8000);
    auto* const cursor = static_cast<CrtOldSmallHeader* volatile*>(&crt_old_small_cursor_0075fb38);
    if (*cursor == storage) *cursor = header->previous;
    if (storage == &crt_old_small_header_0075db18) {
        const auto previous = header->reservation;
        (void)previous;
        header->reservation = reinterpret_cast<std::uint8_t*>(0xffffffffu);
        return;
    }
    auto* previous = header->previous;
    auto* next = header->next;
    static_cast<volatile CrtOldSmallHeader*>(previous)->next = next;
    next = header->next;
    previous = header->previous;
    static_cast<volatile CrtOldSmallHeader*>(next)->previous = previous;
    const auto handle = *static_cast<HANDLE const volatile*>(&crt_heap_handle_00faeb68);
    HeapFree(handle, 0, storage);
}

}
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)

// === src/core/crt_old_small_heap_allocate.cpp ===
#pragma runtime_checks("", off)
namespace nr2003::core {

// Main 006D251A..006D2721. Keep the captured size across callbacks except at native argument reloads.
__declspec(noinline) void* __cdecl crt_old_small_heap_allocate_006d251a(std::uint32_t volatile requested) {
    return legacy_crt::allocate_old_small_pages(requested, crt_old_small_header_0075db18,
        crt_old_small_cursor_0075fb38, create_old_small_region_006d2222,
        [](void* page, std::uint32_t size) { crt_fill_006d5d40(page, static_cast<std::int32_t>(size), 0); });
}

}
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)
