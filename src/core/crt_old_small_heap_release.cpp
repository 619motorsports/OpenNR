#include "crt_old_small_heap.h"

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
