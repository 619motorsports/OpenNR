#include "rts_startup_providers.h"
#include "rts_profile.h"

namespace nr::physics {

// rts.dll 10010B50, 98 bytes. The native filename argument slot becomes the file output slot.
std::int32_t __cdecl rts_memory_load_profiles_10010b50(std::int32_t identifier, const char* filename) {
    const auto id = *reinterpret_cast<volatile std::int32_t*>(&identifier);
    rts_restore_profile_defaults_10010ee0(id);
    const auto* name = *reinterpret_cast<const char* volatile*>(&filename);
    auto** file_slot = reinterpret_cast<void**>(const_cast<char**>(&filename));
    std::int32_t loaded = 0;
    if (rts_profile_open_read_10008340(file_slot, name) != 0) {
        auto* file = *reinterpret_cast<void* volatile*>(file_slot);
        if (rts_profile_load_file_10011380(id, file, 0) != 0)
            loaded = 1;
        else
            rts_restore_profile_defaults_10010ee0(id);
        file = *reinterpret_cast<void* volatile*>(file_slot);
        rts_profile_close_file_10005bf0(file);
    }
    rts_profile_command_line_10011410(id);
    return loaded;
}

// rts.dll 10011380, 130 bytes. The file argument slot also receives the real allocation result.
std::uint32_t __cdecl rts_profile_load_file_10011380(std::int32_t identifier, void* file, std::uint32_t mode) {
    auto* input = *reinterpret_cast<void* volatile*>(&file);
    if (input == nullptr) return 0;
    const auto bytes = rts_profile_file_size_100069f0(input);
    if (bytes == 0) return 1;
    if (rts_memory_allocate_1000c530(reinterpret_cast<void**>(&file), bytes + 1u) == 0)
        return 0;
    auto* buffer = *reinterpret_cast<char* volatile*>(&file);
    if (buffer == nullptr) return 0;
    std::uint32_t loaded = 0;
    if (rts_profile_read_file_10006680(input, buffer, bytes) != 0) {
        const auto current_mode = *reinterpret_cast<volatile std::uint32_t*>(&mode);
        const auto current_id = *reinterpret_cast<volatile std::int32_t*>(&identifier);
        *reinterpret_cast<volatile std::uint8_t*>(reinterpret_cast<std::uintptr_t>(buffer) + bytes) = 0;
        rts_profile_parse_text_10011790(current_id, buffer, current_mode);
        loaded = 1;
    }
    rts_memory_free_1000c5b0(buffer);
    return loaded;
}

}
