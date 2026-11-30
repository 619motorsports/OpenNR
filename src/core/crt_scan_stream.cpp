#include "crt_scan.h"
#include "crt_c_initializers.h"
#include "crt_float_entries.h"

#include <cstring>

namespace nr2003::core {
namespace {

struct ScanRuntime {
    static constexpr auto get = crt_scan_get_006cbaa7;
    static constexpr auto unget = crt_scan_unget_006cbac1;
    static constexpr auto skip_space = crt_scan_skip_space_006cbad8;
    static constexpr auto is_space = is_space_006c4cd1;
    static constexpr auto hex_digit = crt_scan_hex_digit_006cba70;
    static constexpr auto fill = crt_fill_006d5d40;
    static constexpr auto character_set = crt_scan_character_set_0075d248;
    static constexpr auto space_set = crt_scan_space_set_0075d240;
    static constexpr auto shift_left = crt_scan_shift_left;
    static constexpr auto multiply = crt_multiply_006c69f0;

    static __forceinline std::uint32_t classify(std::uint32_t character, std::uint32_t mask) {
        if (multibyte_width_0075d45c > 1)
            return classify_character_006cbb7b(static_cast<std::int32_t>(character), mask);
        return ctype_table_0075d250[static_cast<std::int32_t>(character)] & mask;
    }

    static __forceinline bool is_lead(std::uint32_t character) {
        return (ctype_table_0075d250[character] & 0x8000) != 0;
    }

    static __forceinline char decimal() { return crt_decimal_point_0075d460; }

    static __forceinline void assign_float(std::int32_t type, void* output, const char* text) {
        using Assign = void (__cdecl *)(std::int32_t, void*, const char*);
        reinterpret_cast<Assign>(crt_float_entries_0075d468[2])(type, output, text);
    }

    static __forceinline void convert_wide(wchar_t* output, const char* input) {
        crt_multibyte_character_006d6678(output, input, multibyte_width_0075d45c);
    }
};

} // namespace

// NR2003.exe 006CB04B..006CBA6F, complete original _input parser.
#define NR2003_CRT_SCAN_STREAM_ENTRY crt_scan_stream_006cb04b
#include "crt_scan_stream_body.inc"

} // namespace nr2003::core
