#include "rts_native_io_startup.h"

namespace nr::physics {
namespace {

static_assert(sizeof(STARTUPINFOA) == 68);
static_assert(offsetof(STARTUPINFOA, cbReserved2) == 50);
static_assert(offsetof(STARTUPINFOA, lpReserved2) == 52);

// Shared readable form of the two original page-initialization loops.
void initialize_page(void* page, void* volatile* owner) {
    auto cursor = reinterpret_cast<std::uintptr_t>(page);
    auto end = cursor + 0x480;
    while (cursor < end) {
        auto* entry = reinterpret_cast<RtsLowIo*>(cursor);
        entry->flags = 0;
        entry->handle = INVALID_HANDLE_VALUE;
        entry->lock_initialized = 0;
        reinterpret_cast<volatile std::uint8_t*>(entry)[5] = 10;
        const auto next_base = reinterpret_cast<std::uintptr_t>(*owner);
        cursor += 36;
        end = next_base + 0x480;
    }
}

}

// rts.dll 0x1001ade2, 444 bytes (_ioinit). Retain the unchecked inherited-handle layout.
void __cdecl rts_ioinit() {
    auto* first_page = rts_profile_crt_malloc_100191be(0x480);
    if (first_page == nullptr) rts_profile_crt_fatal_10017da5(27);
    rts_lowio_pages_10059260[0] = first_page;
    rts_lowio_limit_10059360 = 32;
    initialize_page(first_page, &rts_lowio_pages_10059260[0]);
    STARTUPINFOA startup;
    GetStartupInfoA(&startup);
    const auto inherited_data = startup.cbReserved2 != 0 ? startup.lpReserved2 : nullptr;
    if (inherited_data != nullptr) {
        const auto raw_count = *reinterpret_cast<const volatile std::uint32_t*>(inherited_data);
        const auto* flags = reinterpret_cast<const volatile std::uint8_t*>(inherited_data) + 4;
        auto* handles = reinterpret_cast<const volatile HANDLE*>(reinterpret_cast<std::uintptr_t>(flags) + raw_count);
        auto inherited = static_cast<std::int32_t>(raw_count);
        if (inherited >= 2048) inherited = 2048;
        std::uint32_t page_index = 1;
        while (static_cast<std::int32_t>(rts_lowio_limit_10059360) < inherited) {
            auto* page = rts_profile_crt_malloc_100191be(0x480);
            if (page == nullptr) {
                inherited = static_cast<std::int32_t>(rts_lowio_limit_10059360);
                break;
            }
            rts_lowio_limit_10059360 += 32;
            rts_lowio_pages_10059260[page_index] = page;
            initialize_page(page, &rts_lowio_pages_10059260[page_index]);
            ++page_index;
        }
        for (std::int32_t descriptor = 0; descriptor < inherited; ++descriptor) {
            const auto handle = *handles;
            if (handle != INVALID_HANDLE_VALUE) {
                const auto inherited_flags = *flags;
                if ((inherited_flags & 1) != 0 &&
                    ((inherited_flags & 8) != 0 || GetFileType(handle) != FILE_TYPE_UNKNOWN)) {
                    auto* entry = rts_lowio_entry(static_cast<std::uint32_t>(descriptor));
                    entry->handle = *handles;
                    entry->flags = *flags;
                }
            }
            ++handles;
            ++flags;
        }
    }
    for (std::uint32_t descriptor = 0; descriptor < 3; ++descriptor) {
        auto* entry = rts_lowio_entry(descriptor);
        if (entry->handle == INVALID_HANDLE_VALUE) {
            entry->flags = 0x81;
            const DWORD standard = descriptor == 0 ? STD_INPUT_HANDLE : descriptor == 1 ? STD_OUTPUT_HANDLE : STD_ERROR_HANDLE;
            const auto handle = GetStdHandle(standard);
            DWORD type = FILE_TYPE_UNKNOWN;
            if (handle != INVALID_HANDLE_VALUE) type = GetFileType(handle);
            if (handle != INVALID_HANDLE_VALUE && type != FILE_TYPE_UNKNOWN) {
                type &= 0xff;
                entry->handle = handle;
                if (type == FILE_TYPE_CHAR) entry->flags |= 0x40;
                else if (type == FILE_TYPE_PIPE) entry->flags |= 8;
            } else entry->flags |= 0x40;
        } else entry->flags |= 0x80;
    }
    SetHandleCount(rts_lowio_limit_10059360);
}

}
