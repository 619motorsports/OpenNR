#include "../platform/ptr32.h"
#include "lap_time_class.h"
#include <cstdarg>
#include <cstring>

namespace nr2003::menus {

namespace {

using FormatFn = int(__cdecl*)(char*, const char*, ...);
using Crc32Fn = std::uint32_t(__cdecl*)(const std::uint8_t*, std::uint32_t, std::uint32_t);
using FileWriteFn = std::int32_t(__cdecl*)(void*, const void*, std::uint32_t);

inline std::uint32_t write_cstr(std::uint32_t file_addr, const char* text) {
    return lap_class_update_two_rolling_hashes_then_write_papyfile_00412ea0(
        file_addr, nr::platform::ptr_to_u32(text),
        static_cast<std::uint32_t>(std::strlen(text)));
}

} // namespace

// Main 00413130, 334 bytes.
std::uint32_t __cdecl lap_class_write_html_heading_00413130(
    std::uint32_t file_addr, std::uint32_t align_addr,
    std::uint32_t level, std::uint32_t first_line, ...) {
    char buffer[512]{};
    buffer[0] = static_cast<char>(lap_class_data_0076ace8[0]);

    const char* align = (align_addr != 0)
        ? reinterpret_cast<const char*>(align_addr)
        : reinterpret_cast<const char*>(lap_class_data_00721894);
    auto format = reinterpret_cast<FormatFn>(&lap_class_provider_006c4f81);
    format(buffer, reinterpret_cast<const char*>(lap_class_data_0072189c), level, align);
    if (write_cstr(file_addr, buffer) == 0) return 0;

    va_list args;
    va_start(args, first_line);
    std::uint32_t line = first_line;
    bool first = true;
    while (line != 0) {
        if (!first) {
            format(buffer, reinterpret_cast<const char*>(lap_class_data_007218b8));
            if (write_cstr(file_addr, buffer) == 0) {
                va_end(args);
                return 0;
            }
        }
        format(buffer, reinterpret_cast<const char*>(lap_class_data_007218c0),
            reinterpret_cast<const void*>(line));
        if (write_cstr(file_addr, buffer) == 0) {
            va_end(args);
            return 0;
        }
        first = false;
        line = va_arg(args, std::uint32_t);
    }
    va_end(args);

    format(buffer, reinterpret_cast<const char*>(lap_class_data_007218c8), level);
    return write_cstr(file_addr, buffer) != 0 ? 1u : 0u;
}

// Main 00413280, 79 bytes.
std::uint32_t __cdecl lap_class_write_html_heading_terminator_00413280(std::uint32_t file_addr) {
    char tag[8]{};
    std::memcpy(tag, lap_class_data_007218d4, 4);
    std::memcpy(tag + 4, lap_class_data_007218d8, 2);
    tag[6] = static_cast<char>(lap_class_data_007218da[0]);
    return write_cstr(file_addr, tag) != 0 ? 1u : 0u;
}

// Main 00413360, 88 bytes.
std::uint32_t __cdecl lap_class_write_html_document_terminator_00413360(std::uint32_t file_addr) {
    char tag[12]{};
    std::memcpy(tag, lap_class_data_007218e4, 4);
    std::memcpy(tag + 4, lap_class_data_007218e8, 4);
    std::memcpy(tag + 8, lap_class_data_007218ec, 2);
    tag[10] = static_cast<char>(lap_class_data_007218ee[0]);
    return write_cstr(file_addr, tag) != 0 ? 1u : 0u;
}

// Main 00413500, 77 bytes.
std::uint32_t __cdecl lap_class_write_html_row_opener_00413500(
    std::uint32_t file_addr, std::uint32_t align_addr) {
    char buffer[64];
    const char* align = (align_addr != 0)
        ? reinterpret_cast<const char*>(align_addr)
        : reinterpret_cast<const char*>(lap_class_data_0072194c);
    reinterpret_cast<FormatFn>(&lap_class_provider_006c4f81)(
        buffer, reinterpret_cast<const char*>(lap_class_data_00721954), align);
    return write_cstr(file_addr, buffer) != 0 ? 1u : 0u;
}

// Main 00413550, 67 bytes.
std::uint32_t __cdecl lap_class_write_html_row_terminator_00413550(std::uint32_t file_addr) {
    char tag[8];
    std::memcpy(tag, lap_class_data_00721970, 4);
    std::memcpy(tag + 4, lap_class_data_00721974, 4);
    return write_cstr(file_addr, tag) != 0 ? 1u : 0u;
}

// Main 004136F0, 318 bytes.
std::uint32_t __cdecl lap_class_write_html_cell_004136f0(
    std::uint32_t file_addr, std::uint32_t align_addr, std::uint32_t first_line, ...) {
    char buffer[512]{};
    buffer[0] = static_cast<char>(lap_class_data_0076acee[0]);

    const char* align = (align_addr != 0)
        ? reinterpret_cast<const char*>(align_addr)
        : reinterpret_cast<const char*>(lap_class_data_007219d8);
    auto format = reinterpret_cast<FormatFn>(&lap_class_provider_006c4f81);
    format(buffer, reinterpret_cast<const char*>(lap_class_data_007219e0), align);
    if (write_cstr(file_addr, buffer) == 0) return 0;

    va_list args;
    va_start(args, first_line);
    std::uint32_t line = first_line;
    bool first = true;
    while (line != 0) {
        if (!first) {
            format(buffer, reinterpret_cast<const char*>(lap_class_data_00721a00));
            if (write_cstr(file_addr, buffer) == 0) {
                va_end(args);
                return 0;
            }
        }
        format(buffer, reinterpret_cast<const char*>(lap_class_data_00721a08),
            reinterpret_cast<const void*>(line));
        if (write_cstr(file_addr, buffer) == 0) {
            va_end(args);
            return 0;
        }
        first = false;
        line = va_arg(args, std::uint32_t);
    }
    va_end(args);

    format(buffer, reinterpret_cast<const char*>(lap_class_data_00721a10));
    return write_cstr(file_addr, buffer) != 0 ? 1u : 0u;
}

// Main 00412EA0, 65 bytes.
std::uint32_t __cdecl lap_class_update_two_rolling_hashes_then_write_papyfile_00412ea0(
    std::uint32_t file_addr, std::uint32_t data_addr, std::uint32_t length) {
    auto crc32 = reinterpret_cast<Crc32Fn>(&lap_class_provider_005f75c0);
    const auto* bytes = reinterpret_cast<const std::uint8_t*>(data_addr);
    auto& hash1 = *reinterpret_cast<volatile std::uint32_t*>(lap_class_data_0076acdc);
    auto& hash2 = *reinterpret_cast<volatile std::uint32_t*>(lap_class_data_0076ace0);
    hash1 = crc32(bytes, length, hash1);
    hash2 = crc32(bytes, length, hash2);
    auto file_write = reinterpret_cast<FileWriteFn>(&lap_class_provider_005cfd2c);
    return static_cast<std::uint32_t>(file_write(reinterpret_cast<void*>(file_addr), bytes, length));
}

// Main 004132D0, 141 bytes.
std::uint32_t __cdecl lap_class_write_html_table_opener_004132d0(
    std::uint32_t file_addr, std::uint32_t align_addr,
    std::uint32_t border, std::uint32_t extra_addr) {
    char buffer[512]{};
    buffer[0] = static_cast<char>(lap_class_data_0076ace9[0]);

    const char* extra = (extra_addr != 0)
        ? reinterpret_cast<const char*>(extra_addr)
        : reinterpret_cast<const char*>(lap_class_data_0076acea);
    const char* align = (align_addr != 0)
        ? reinterpret_cast<const char*>(align_addr)
        : reinterpret_cast<const char*>(lap_class_data_007218dc);
    reinterpret_cast<FormatFn>(&lap_class_provider_006c4f81)(
        buffer, reinterpret_cast<const char*>(lap_class_data_006eca68), border, align, extra);
    return write_cstr(file_addr, buffer) != 0 ? 1u : 0u;
}

} // namespace nr2003::menus
