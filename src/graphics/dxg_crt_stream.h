#pragma once

#include <cstdarg>
#include <cstdint>

namespace nr::graphics {

struct DxgCrtStream {
    std::uint8_t* volatile current;
    volatile std::int32_t remaining;
    std::uint8_t* volatile buffer;
    volatile std::uint32_t flags;
    volatile std::int32_t descriptor;
    std::int32_t character_buffer;
    std::int32_t buffer_size;
    char* volatile temporary_name;
};

void __cdecl dxg_crt_allocate_stream_buffer_10091c3a(DxgCrtStream*);
int __cdecl dxg_crt_flush_character_10089ec0(unsigned char, DxgCrtStream*);
int __cdecl dxg_crt_scan_stream_10089311(DxgCrtStream*, const char*, std::va_list);
int __cdecl dxg_crt_format_stream_10089fd8(DxgCrtStream*, const char*, std::va_list);
int __cdecl dxg_crt_vsnprintf_10087361(char*, std::int32_t, const char*, std::va_list);
int __cdecl dxg_crt_snprintf_10086da3(char*, std::int32_t, const char*, ...);
std::int32_t __cdecl dxg_crt_parse_decimal_100873b1(const char*);

extern volatile std::int32_t dxg_crt_character_width_100b207c;
extern const volatile std::uint16_t* volatile dxg_crt_character_classes_100b1e70;
std::int32_t __cdecl dxg_crt_classify_character_10089e4b(std::int32_t, std::int32_t);

// 10086132, 10086160, 100861B5 and 100861DD use the same lookup.
inline bool dxg_crt_has_class(int character, int mask) {
    if (dxg_crt_character_width_100b207c > 1)
        return dxg_crt_classify_character_10089e4b(character, mask) != 0;
    const auto table = reinterpret_cast<std::uintptr_t>(dxg_crt_character_classes_100b1e70);
    const auto* flags = reinterpret_cast<const volatile std::uint16_t*>(
        table + static_cast<std::uint32_t>(character) * 2);
    return (*flags & mask) != 0;
}

} // namespace nr::graphics
