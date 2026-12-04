#include "../graphics/ogl_float_conversion.h"

// Config and rend_ogl use the same number routines. Bind the shared code to Config's own state.
#pragma comment(linker, "/alternatename:?ogl_decimal_point_10072bb0@graphics@nr@@3IA=?crt_decimal_point_00433a4c@config@menus@nr2003@@3IC")
#pragma comment(linker, "/alternatename:?ogl_multibyte_width_10072bac@graphics@nr@@3HA=?character_width_00433a48@config@menus@nr2003@@3HC")
#pragma comment(linker, "/alternatename:?ogl_character_types_100729a0@graphics@nr@@3PBGB=?character_classes_0043383c@config@menus@nr2003@@3RDED")
#pragma comment(linker, "/alternatename:?classify_ogl_character_1005d34b@graphics@nr@@YAIHI@Z=?classify_character_004263e3@config@menus@nr2003@@YAIII@Z")
#pragma comment(linker, "/alternatename:?ogl_strcpy_1005fed0@graphics@nr@@YAPADPADPBD@Z=?copy_string_004261a0@config@menus@nr2003@@YAPADPADPBD@Z")
#pragma comment(linker, "/alternatename:?ogl_strlen_1005d2d0@graphics@nr@@YAIPBD@Z=?string_length_00429910@config@menus@nr2003@@YAIPBD@Z")
#pragma comment(linker, "/alternatename:?zero_ogl_memory_1005ffc0@graphics@nr@@YAPAXPAXHI@Z=?fill_bytes_00429570@config@menus@nr2003@@YAPAXPAXHI@Z")
#pragma comment(linker, "/alternatename:?move_ogl_memory_10060020@graphics@nr@@YAPAXPAXPBXI@Z=?move_bytes_004295d0@config@menus@nr2003@@YAPAXPAXPBXI@Z")

namespace nr::graphics {
// The Config copies at 0042F960, 00433D70, and 00433D88.
const char ogl_exponent_template_10067448[6] = "e+000";
OglFloatDescriptor ogl_double_descriptor_10072ec8 = {{1024, -1023, 53, 11, 64, 1023}};
OglFloatDescriptor ogl_single_descriptor_10072ee0 = {{128, -127, 24, 8, 32, 127}};
}

namespace nr2003::menus::config {
// Config 00425B32. Uppercase format and uppercase exponent are separate inputs.
void __cdecl format_config_float_00425b32(const void* argument, char* buffer,
    std::int32_t format, std::int32_t digits, std::int32_t capitals) {
    const auto* value = static_cast<const double*>(argument);
    if (format == 'e' || format == 'E')
        nr::graphics::format_ogl_exponential_1005a764(value, buffer, digits, capitals);
    else if (format == 'f')
        nr::graphics::format_ogl_fixed_1005a887(value, buffer, digits);
    else
        nr::graphics::format_ogl_general_1005a983(value, buffer, digits, capitals);
}

// Config 00425842. Ignore the parse status and store the native result words in order.
void __cdecl assign_config_float_00425842(std::int32_t is_double, void* destination, const char* text) {
    auto* const output = static_cast<volatile std::uint32_t*>(destination);
    if (is_double != 0) {
        std::uint32_t words[2];
        nr::graphics::parse_ogl_double_1005fce6(words, text);
        output[0] = words[0];
        output[1] = words[1];
    } else {
        std::uint32_t word;
        nr::graphics::parse_ogl_single_1005fd13(&word, text);
        output[0] = word;
    }
}
}
