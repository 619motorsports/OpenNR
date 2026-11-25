#include "rts_native_scan.h"
#include "core/crt_scan_algorithm.h"

namespace nr::physics {
namespace {

struct RtsScanImage {
    static std::uint32_t width() {
        return *reinterpret_cast<volatile std::int32_t*>(&rts_profile_multibyte_width_1002c83c);
    }
    static std::uint8_t decimal_point() {
        return *reinterpret_cast<volatile std::uint8_t*>(&rts_decimal_point_1002c840);
    }
    static std::uint32_t classify(std::uint32_t character, std::uint32_t mask) {
        if (static_cast<std::int32_t>(width()) > 1)
            return rts_isctype(static_cast<std::int32_t>(character), mask);
        auto* table = *reinterpret_cast<std::uint16_t* volatile*>(&rts_profile_character_pointer_1002c630);
        return *reinterpret_cast<const volatile std::uint8_t*>(
            reinterpret_cast<const std::uint8_t*>(table) + static_cast<std::int32_t>(character) * 2) & mask;
    }
    static bool is_space(std::uint32_t character) { return rts_profile_isspace_10016a3f(character) != 0; }
    static bool is_lead_byte(std::uint32_t character) {
        auto* table = *reinterpret_cast<std::uint16_t* volatile*>(&rts_profile_character_pointer_1002c630);
        return (*reinterpret_cast<const volatile std::uint8_t*>(
            reinterpret_cast<const std::uint8_t*>(table) + (character & 0xff) * 2 + 1) & 0x80) != 0;
    }
    static std::uint32_t get(RtsFile* stream) { return rts_scan_get_10019d54(stream); }
    static void unget(std::uint32_t character, RtsFile* stream) { rts_scan_unget_10019d6e(character, stream); }
    static std::uint32_t skip_space(std::uint32_t* count, RtsFile* stream) {
        return rts_scan_skip_space_10019d85(count, stream);
    }
    static const char* character_set() { return rts_scan_character_set_1002c620; }
    static const char* space_set() { return rts_scan_space_set_1002c618; }
    static void clear_bitmap(std::uint8_t (&map)[32]) { rts_profile_fill_bytes_1001e930(map, 0, sizeof map); }
    static void to_wide(wchar_t* output, const char* input) { rts_mbtowc_1001e808(output, input, width()); }
    static void assign_float(int wide, void* output, const char* text) {
        rts_float_dispatch.assign(wide, output, text);
    }
    static std::uint32_t hex_digit(std::uint32_t character) { return rts_scan_hex_digit_10019d1d(character); }
    static std::uint64_t shift_left(std::uint64_t number, std::uint8_t bits) {
        return rts_scan_shift_left(number, bits);
    }
    static std::uint64_t multiply_by_ten(std::uint64_t number) { return rts_multiply64_1001a340(number, 10); }
};

}

// rts.dll 100192F8..10019D1D. Only the parser is shared with the other images.
std::int32_t __cdecl rts_input_100192f8(RtsFile* stream, const char* format_text, void* const* arguments) {
    return crt_detail::scan_stream<RtsScanImage>(stream, format_text, arguments);
}

}
