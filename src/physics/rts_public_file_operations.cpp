#include "rts_ptr32_compat.h"
#include "../platform/msvc_alias.h"
#include "rts_directory_operation.h"
#include "rts_profile_command_line.h"
#include "rts_profile_locale.h"
#include "rts_startup_providers.h"

#ifdef _WIN32
#include <intrin.h>

#if !defined(__clang__) || !defined(_M_IX86)
#error The public file operations require the Clang i686 directory frame profile.
#endif
#endif

#ifdef __clang__
#define NR_RTS_MUSTTAIL [[clang::musttail]]
#else
#define NR_RTS_MUSTTAIL
#endif

namespace nr::physics {

extern "C" char rts_filename_forbidden_1002b2a4[10];
extern "C" char rts_reserved_filenames_1002b2b0[28];

namespace {
using Word = std::uint32_t;
NR_ASSERT_LAYOUT_32((sizeof(void*) == sizeof(Word)), "");

// The dispatcher writes the result and receives pointers to the caller's argument words.
template<Word Command, unsigned ArgumentCount = 1>
__forceinline Word dispatch_file_operation(const volatile Word* homes) {
    volatile Word packet[6];
    packet[1] = ArgumentCount != 0 ? nr::physics::rts_ptr_to_u32(homes) : 0;
    packet[2] = ArgumentCount == 2 ? nr::physics::rts_ptr_to_u32(homes + 1) : 0;
    packet[3] = 0;
    packet[4] = 0;
    packet[5] = Command;
    auto* result = const_cast<Word*>(packet);
    static_cast<RtsMemoryDispatch volatile&>(rts_memory_dispatch_1002bba0)(
        rts_directory_operation_10005290, reinterpret_cast<void**>(result), result + 1);
    return packet[0];
}

__forceinline bool direct_file_operation() {
    return static_cast<RtsMemoryPredicate volatile&>(rts_memory_direct_enabled_1002bb9c)() == 1;
}

__forceinline bool dispatch_file_operation_enabled() {
    if (static_cast<RtsMemoryPredicate volatile&>(rts_memory_dispatch_enabled_1002bb98)() == 1)
        return true;
    static_cast<RtsMemoryPredicate volatile&>(rts_memory_unavailable_1002bb94)();
    return false;
}

// 100169EA: the narrow path reads a byte using the sign-extended input.
__forceinline std::int32_t filename_digit(std::int32_t character) {
    if (static_cast<const volatile std::int32_t&>(rts_profile_multibyte_width_1002c83c) > 1)
        return rts_isctype(character, 4);
    const auto* table = static_cast<std::uint16_t* volatile&>(rts_profile_character_pointer_1002c630);
#ifndef _WIN32
    const auto address = reinterpret_cast<std::uintptr_t>(table) + static_cast<std::intptr_t>(character) * 2;
    return *reinterpret_cast<const volatile std::uint8_t*>(address) & 4;
#else
    const auto address = nr::physics::rts_ptr_to_u32(table) + 2u * static_cast<Word>(character);
    return *reinterpret_cast<const volatile std::uint8_t*>(address) & 4;
#endif
}

} // namespace

// 10005CE0, fileRename. The raw provider receives the same cdecl homes.
Word __cdecl rts_file_rename_10005ce0(Word source, Word destination) {
#ifndef _WIN32
    volatile Word homes[2] = {source, destination};
#else
    (void)source;
    (void)destination;
    auto* homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
#endif
    if (direct_file_operation()) {
        const auto dst = homes[1];
        NR_RTS_MUSTTAIL return rts_directory_raw_10005670(homes[0], dst);
    }
    return dispatch_file_operation_enabled() ? dispatch_file_operation<8, 2>(homes) : 0;
}

// 10005D60, fileDelete.
Word __cdecl rts_file_delete_10005d60(Word path) {
#ifndef _WIN32
    volatile Word homes[1] = {path};
#else
    (void)path;
    auto* homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
#endif
    if (direct_file_operation()) {
        NR_RTS_MUSTTAIL return rts_directory_raw_10005690(homes[0]);
    }
    return dispatch_file_operation_enabled() ? dispatch_file_operation<9>(homes) : 0;
}

// RTS 10005EF0 and 10005FF0.
Word __cdecl rts_file_find_first_10005ef0(Word output, Word pattern_arg) {
#ifndef _WIN32
    volatile Word homes[2] = {output, pattern_arg};
#else
    (void)output;
    (void)pattern_arg;
    auto* homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
#endif
    if (direct_file_operation()) {
        const auto pattern = homes[1];
        NR_RTS_MUSTTAIL return rts_directory_raw_100056b0(homes[0], pattern);
    }
    return dispatch_file_operation_enabled() ? dispatch_file_operation<10, 2>(homes) : 0;
}

Word __cdecl rts_file_find_next_10005ff0(Word output) {
#ifndef _WIN32
    volatile Word homes[1] = {output};
#else
    (void)output;
    auto* homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
#endif
    if (direct_file_operation()) {
        NR_RTS_MUSTTAIL return rts_directory_raw_10005830(homes[0]);
    }
    return dispatch_file_operation_enabled() ? dispatch_file_operation<12>(homes) : 0;
}

// 100061B0, fileMkDir.
Word __cdecl rts_file_mkdir_100061b0(Word path) {
#ifndef _WIN32
    volatile Word homes[1] = {path};
#else
    (void)path;
    auto* homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
#endif
    if (direct_file_operation()) {
        NR_RTS_MUSTTAIL return rts_directory_raw_100058a0(homes[0]);
    }
    return dispatch_file_operation_enabled() ? dispatch_file_operation<16>(homes) : 0;
}

// 10006220, fileRenameDir. Both routes reuse the fileRename operation.
Word __cdecl rts_file_rename_dir_10006220(Word source, Word destination_arg) {
#ifndef _WIN32
    volatile Word homes[2] = {source, destination_arg};
#else
    (void)source;
    (void)destination_arg;
    auto* homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
#endif
    if (direct_file_operation()) {
        const auto destination = homes[1];
        NR_RTS_MUSTTAIL return rts_directory_raw_10005670(homes[0], destination);
    }
    return dispatch_file_operation_enabled() ? dispatch_file_operation<8, 2>(homes) : 0;
}

// 10006250, fileDeleteDir. The provider removes files and subdirectories.
Word __cdecl rts_file_delete_dir_10006250(Word path) {
#ifndef _WIN32
    volatile Word homes[1] = {path};
#else
    (void)path;
    auto* homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
#endif
    if (direct_file_operation()) {
        NR_RTS_MUSTTAIL return rts_directory_raw_100058c0(homes[0]);
    }
    return dispatch_file_operation_enabled() ? dispatch_file_operation<17>(homes) : 0;
}

// 10006700, fileReadDouble. No floating-point conversion occurs.
Word __cdecl rts_file_read_double_10006700(void* file, double* output) {
    return rts_profile_read_file_10006680(file, output, 8) == 1;
}

// 10006740, fileReadInt8. The provider writes at most one byte.
Word __cdecl rts_file_read_int8_10006740(void* file, signed char* output) {
    return rts_profile_read_file_10006680(file, output, 1) == 1;
}

// 10006880, fileSeekFromEnd. Pass the signed distance bits unchanged and
// keep the full status word returned by the virtual file or dispatcher.
Word __cdecl rts_file_seek_end_10006880(Word file, Word distance_arg) {
#ifndef _WIN32
    volatile Word homes[2] = {file, distance_arg};
#else
    (void)file;
    (void)distance_arg;
    auto* homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
#endif
    if (direct_file_operation()) {
        const auto distance = homes[1];
        NR_RTS_MUSTTAIL return rts_directory_raw_10005ae0(homes[0], distance);
    }
    return dispatch_file_operation_enabled() ? dispatch_file_operation<25, 2>(homes) : 0;
}

// 10006B10, fileNameIsValid. The legacy bool is in AL. Keep the upper EAX
// bits from the offending byte address or final prefix address where used.
Word __cdecl rts_file_name_is_valid_10006b10(const char* name) {
    if (const auto* forbidden = rts_profile_find_marker_100172d0(name, rts_filename_forbidden_1002b2a4))
        return nr::physics::rts_ptr_to_u32(forbidden) & 0xffffff00u;

    for (unsigned offset = 0; offset != 16; offset += 4) {
        if (rts_compare_profile_names_100180e0(name, rts_reserved_filenames_1002b2b0 + offset) == 0)
            return 0;
    }

    const auto* end = name;
    while (*static_cast<const volatile char*>(end) != '\0') ++end;
    if (end - name <= 3) return 1;

    const auto* final_prefix = rts_reserved_filenames_1002b2b0 + 24;
    for (auto* prefix = final_prefix - 4; prefix <= final_prefix; prefix += 4) {
        if (name[0] != prefix[0] || name[1] != prefix[1] || name[2] != prefix[2]) continue;
        do {
            if (filename_digit(static_cast<signed char>(*--end)) == 0) return 1;
        } while (end != name + 3);
        return 0;
    }
    return (nr::physics::rts_ptr_to_u32(final_prefix) & 0xffffff00u) | 1u;
}

// RTS 10007EE0. The direct path forwards the original argument.
std::int32_t __cdecl rts_memory_change_directory_10007ee0(const char* path) {
#ifndef _WIN32
    if (direct_file_operation()) {
        return rts_change_directory_direct_10007bb0(path);
    }
    volatile Word homes[1] = {nr::physics::rts_ptr_to_u32(path)};
    return dispatch_file_operation_enabled() ? static_cast<std::int32_t>(dispatch_file_operation<1>(homes)) : 0;
#else
    (void)path;
    auto* homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    if (direct_file_operation()) {
        NR_RTS_MUSTTAIL return rts_change_directory_direct_10007bb0(reinterpret_cast<const char*>(homes[0]));
    }
    return dispatch_file_operation_enabled() ? static_cast<std::int32_t>(dispatch_file_operation<1>(homes)) : 0;
#endif
}

// RTS 10008450, 100084D0, and 10008540. These search library entries.
Word __cdecl rts_archive_find_first_10008450(Word output, Word pattern_arg) {
#ifndef _WIN32
    volatile Word homes[2] = {output, pattern_arg};
#else
    (void)output;
    (void)pattern_arg;
    auto* homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
#endif
    if (direct_file_operation()) {
        const auto pattern = homes[1];
        NR_RTS_MUSTTAIL return rts_directory_raw_10008360(homes[0], pattern);
    }
    return dispatch_file_operation_enabled() ? dispatch_file_operation<30, 2>(homes) : 0;
}

Word __cdecl rts_archive_find_next_100084d0(Word output) {
#ifndef _WIN32
    volatile Word homes[1] = {output};
#else
    (void)output;
    auto* homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
#endif
    if (direct_file_operation()) {
        NR_RTS_MUSTTAIL return rts_directory_raw_10008420(homes[0]);
    }
    return dispatch_file_operation_enabled() ? dispatch_file_operation<31>(homes) : 0;
}

Word __cdecl rts_archive_find_done_10008540() {
    if (direct_file_operation()) {
        NR_RTS_MUSTTAIL return rts_directory_raw_10008430();
    }
    return dispatch_file_operation_enabled() ? dispatch_file_operation<32, 0>(nullptr) : 0;
}
} // namespace nr::physics
