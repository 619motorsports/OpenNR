#include "main_surface_validation.h"
#include <intrin.h>

#if defined(_WIN32) && (!defined(_MSC_VER) || !defined(_M_IX86))
#error These recovered functions require MSVC x86.
#endif

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
std::int32_t __cdecl validate_startup_surface_header_005eb640(void*, unsigned long, unsigned long, long, PapyFile*);
std::int32_t __cdecl skip_startup_surface_data_005eb7f0(void*, unsigned long, unsigned long, long, PapyFile*);

// Server 005EB6C0 rejects palette chunks.
std::int32_t __cdecl startup_surface_reject_005eb6c0(void*, unsigned long, unsigned long, long, PapyFile*) {
    return 0;
}

static piffParseList surface_validation_00754464[3]{
    {0x424d4844, validate_startup_surface_header_005eb640},
    {0x434d4150, startup_surface_reject_005eb6c0},
    {0x44415441, skip_startup_surface_data_005eb7f0},
};
#else
namespace nr2003::menus {

// NR2003.exe 007553FC, three eight-byte records. The parser receives count three.
MainSurfaceEntry main_surface_validation_table_007553fc[3] = {
    {0x424d4844, validate_main_surface_header_005ebb30},
    {0x434d4150, main_surface_reject_005ebbb0},
    {0x44415441, skip_main_surface_data_005ebce0},
};
#endif

#pragma runtime_checks("", off)
#if defined(NR2003_SERVER_FOREGROUND)
// Server 005EB4D0..005EB541.
__declspec(noinline) std::int32_t __cdecl skip_startup_surface_005eb4d0(PapyFile*) {
    auto* entries = surface_validation_00754464;
#else
// NR2003.exe 005EB9C0..005EBA31, 114 bytes. Reuse the actual file home as identifier output.
__declspec(noinline) std::int32_t __cdecl skip_main_surface_005eb9c0(PapyFile*) {
    auto* entries = reinterpret_cast<::piffParseList*>(main_surface_validation_table_007553fc);
#endif
    using U = std::uint32_t;
    auto* home = static_cast<volatile U*>(_AddressOfReturnAddress()) + 1;
    auto* file = reinterpret_cast<::PapyFile*>(home[0]);
    volatile unsigned long version;
    volatile long size;
    if (::piffPeekChunkHeader(reinterpret_cast<unsigned long*>(const_cast<U*>(home)),
        const_cast<unsigned long*>(&version), const_cast<long*>(&size), file) == 0) return 0;
    if (home[0] != 0x424D4150u) return 0;
    U context[5];
    auto* bytes = reinterpret_cast<volatile std::uint8_t*>(context);
    bytes[14] = 0;
    bytes[15] = 1;
    *reinterpret_cast<volatile U*>(bytes + 16) = 0;
    if (::piffParseContainer(context, entries, 3, file) == 0) return 0;
    if (bytes[14] == 0) return 0;
    return 1;
}

#if defined(NR2003_SERVER_FOREGROUND)
// Server 005EB640..005EB6B6.
__declspec(noinline) std::int32_t __cdecl validate_startup_surface_header_005eb640(
#else
// NR2003.exe 005EBB30..005EBBA6, 119 bytes. Capture context only after the header gates.
__declspec(noinline) std::int32_t __cdecl validate_main_surface_header_005ebb30(
#endif
    void*, unsigned long, unsigned long, long, ::PapyFile*) {
    using U = std::uint32_t;
    auto* home = static_cast<volatile U*>(_AddressOfReturnAddress()) + 1;
    auto* file = reinterpret_cast<::PapyFile*>(home[4]);
    volatile unsigned long version;
    volatile long size;
    if (::piffReadChunkHeader(reinterpret_cast<unsigned long*>(const_cast<U*>(home + 4)),
        const_cast<unsigned long*>(&version), const_cast<long*>(&size), file) == 0) return 0;
    const U actual_identifier = home[4];
    const U identifier = home[1];
    if (actual_identifier != identifier) return 0;
    const U actual_version = version;
    const U expected_version = home[2];
    if (actual_version != expected_version) return 0;
    const U expected_size = home[3];
    const U actual_size = static_cast<U>(size);
    if (actual_size != expected_size || expected_size != 14) return 0;
    auto* context = reinterpret_cast<volatile std::uint8_t*>(home[0]);
    if (::_fileReadExact(file, const_cast<std::uint8_t*>(context), 14) == 0) return 0;
    context[14] = 1;
    return 1;
}

#if defined(NR2003_SERVER_FOREGROUND)
// Server 005EB7F0..005EB84D.
__declspec(noinline) std::int32_t __cdecl skip_startup_surface_data_005eb7f0(
#else
// NR2003.exe 005EBCE0..005EBD3D, 94 bytes. Return the genuine seek result without normalization.
__declspec(noinline) std::int32_t __cdecl skip_main_surface_data_005ebce0(
#endif
    void*, unsigned long, unsigned long, long, ::PapyFile*) {
    using U = std::uint32_t;
    auto* home = static_cast<volatile U*>(_AddressOfReturnAddress()) + 1;
    auto* file = reinterpret_cast<::PapyFile*>(home[4]);
    volatile unsigned long version;
    volatile long size;
    if (::piffReadChunkHeader(reinterpret_cast<unsigned long*>(const_cast<U*>(home + 4)),
        const_cast<unsigned long*>(&version), const_cast<long*>(&size), file) == 0) return 0;
    const U actual_identifier = home[4];
    const U identifier = home[1];
    if (actual_identifier != identifier) return 0;
    const U expected_size = home[3];
    const U actual_size = static_cast<U>(size);
    if (actual_size != expected_size) return 0;
    const U actual_version = version;
    const U expected_version = home[2];
    if (actual_version != expected_version) return 0;
    return static_cast<std::int32_t>(::fileSeekFromCurrent(file, static_cast<long>(expected_size)));
}
#pragma runtime_checks("", restore)

}
