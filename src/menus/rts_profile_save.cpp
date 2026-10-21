#include "rts_profile_save.h"
#include "physics/rts_archive_file.h"
#include "physics/rts_startup_providers.h"
#include "network/rts_message_format.h"

#include <cstdarg>

namespace nr::physics {

// rts.dll 10010E30..10010E6A. The public filename word becomes the file output word.
__declspec(noinline) std::uint32_t __cdecl rts_save_profiles_10010e30(std::int32_t identifier, const char* filename) {
    const auto* name = *reinterpret_cast<const char* volatile*>(&filename);
    auto** file_slot = reinterpret_cast<void**>(const_cast<char**>(&filename));
    std::uint32_t saved = 0;
    if (rts_archive_create_report_10005c60(file_slot, name) != 0) {
        const auto id = *reinterpret_cast<volatile std::int32_t*>(&identifier);
        saved = rts_serialize_profiles_10011af0(id, *reinterpret_cast<void* volatile*>(file_slot));
        rts_profile_close_file_10005bf0(*reinterpret_cast<void* volatile*>(file_slot));
    }
    return saved;
}

// rts.dll 100065C0..100065F6. A negative formatter result remains a wrapped write length.
__declspec(noinline) std::uint32_t __cdecl rts_profile_printf_100065c0(void* file, const char* format, ...) {
    char buffer[1024];
    va_list arguments;
    va_start(arguments, format);
    const auto length = nr2003::network::rts_format_buffer_arguments_10016e7c(buffer, format, arguments);
    va_end(arguments);
    return rts_archive_file_write_10006a80(*reinterpret_cast<void* volatile*>(&file), buffer,
                                        static_cast<std::uint32_t>(length));
}
}
