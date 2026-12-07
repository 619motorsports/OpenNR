#include "../platform/msvc_alias.h"
#include "task_thread.h"

#include <windows.h>
#include <cstddef>
#include <cstdint>

namespace nr2003::server {

extern volatile LCID crt_ctype_locale_00f9e418;
extern UINT crt_locale_codepage_00f9e428;
extern const std::uint16_t* volatile crt_ctype_0075c2c0;
extern volatile std::int32_t crt_character_width_0075c4cc;
extern volatile std::int32_t crt_locale_writers_00fadcec;
extern volatile LONG crt_locale_readers_00fadcf0;
void __cdecl crt_lock_006cfd46(std::int32_t);
void __cdecl crt_unlock_006cfda7(std::int32_t);
std::int32_t* __cdecl crt_errno_006d0096();

volatile LONG startup_log_signal_00755764 = -1;
char startup_log_name_00f77708[64];
wchar_t startup_log_wide_name_00f841f8[64];
struct StartupLogPath {
    std::uint32_t session_checksum[4];
    char directory[0x104];
};
NR_ASSERT_LAYOUT_32((offsetof(StartupLogPath, directory) == 0x10), "");
StartupLogPath startup_log_path_00f778c8;

namespace {

bool is_lead(unsigned char byte) {
    return (crt_ctype_0075c2c0[byte] & 0x8000) != 0;
}

// Server 006D61E5. A failed lead-pair conversion can still consume the pair.
std::int32_t convert_character(wchar_t* output, const char* input, std::uint32_t count) {
    if (!input || count == 0) return 0;
    const auto character = static_cast<unsigned char>(*input);
    if (character == 0) {
        if (output) *output = 0;
        return 0;
    }
    if (!crt_ctype_locale_00f9e418) {
        if (output) *output = character;
        return 1;
    }
    if (is_lead(character)) {
        auto width = crt_character_width_0075c4cc;
        if (width > 1) {
            if (static_cast<std::int32_t>(count) < width) goto failed;
            const auto converted = MultiByteToWideChar(crt_locale_codepage_00f9e428,
                MB_PRECOMPOSED | MB_ERR_INVALID_CHARS, input, width, output, output ? 1 : 0);
            width = crt_character_width_0075c4cc;
            if (converted) return width;
        }
        if (static_cast<std::uint32_t>(width) <= count && input[1] != 0) return width;
    } else if (MultiByteToWideChar(crt_locale_codepage_00f9e428,
        MB_PRECOMPOSED | MB_ERR_INVALID_CHARS, input, 1, output, output ? 1 : 0)) {
        return 1;
    }
failed:
    *crt_errno_006d0096() = 42;
    return -1;
}

} // namespace

// Server 006D6188. The writer path uses CRT lock 19 instead of the reader count.
std::int32_t __cdecl convert_locale_character_006d6188(wchar_t* output, const char* input, std::uint32_t count) {
    InterlockedIncrement(&crt_locale_readers_00fadcf0);
    const bool locked = crt_locale_writers_00fadcec != 0;
    if (locked) {
        InterlockedDecrement(&crt_locale_readers_00fadcf0);
        crt_lock_006cfd46(19);
    }
    const auto result = convert_character(output, input, count);
    if (locked) crt_unlock_006cfda7(19);
    else InterlockedDecrement(&crt_locale_readers_00fadcf0);
    return result;
}

namespace {

// Only the startup format: L"%%.%dS" with precision 63 yields L"%.63S".
void write_startup_wide_name(wchar_t* output, const char* name) {
    unsigned slots = 0;
    auto* scan = reinterpret_cast<const unsigned char*>(name);
    for (; slots < 63 && *scan != 0; ++slots) scan += is_lead(*scan) ? 2 : 1;
    wchar_t unit{};
    while (slots--) {
        const auto stride = convert_locale_character_006d6188(&unit, name, crt_character_width_0075c4cc);
        if (stride < 1) break;
        *output++ = unit;
        name += stride;
    }
    *output = 0;
}

} // namespace

// Server 0061C850.
void __cdecl begin_0061c850(const char* name, const char* directory) {
    startup_log_signal_00755764 = -1;
    core::copy_n_006c4b00(startup_log_name_00f77708, name, 63);
    startup_log_name_00f77708[63] = 0;
    write_startup_wide_name(startup_log_wide_name_00f841f8, name);

    auto& path = startup_log_path_00f778c8.directory;
    core::copy_n_006c4b00(path, directory, 0x102);
    path[0x102] = 0;
    unsigned length = 0;
    while (path[length] != 0) ++length;
    // An empty path checks the last byte of the preceding checksum.
    const auto previous = length ? path[length - 1] :
        static_cast<char>(startup_log_path_00f778c8.session_checksum[3] >> 24);
    if (previous != '\\') {
        path[length] = '\\';
        path[length + 1] = 0;
    }
}

// Server 0061C8F0.
char* __cdecl startup_product_name_0061c8f0() {
    return startup_log_name_00f77708;
}

} // namespace nr2003::server
