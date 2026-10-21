#include "rts_profile_save.h"
#include "physics/rts_archive_file.h"
#include "physics/rts_startup_providers.h"

namespace nr::physics {
using archive_detail::field;
using archive_detail::add;

namespace {
const char* profile_text(void* value, std::uint32_t slot, char* buffer) {
    auto* table = field<void*>(value);
    using Text = const char*(__thiscall*)(void*, char*, std::uint32_t);
    return reinterpret_cast<Text>(field<void*>(table, slot))(value, buffer, 0x400);
}

std::uint8_t profile_equals_default(void* value) {
    auto* table = field<void*>(value);
    return reinterpret_cast<std::uint8_t(__thiscall*)(void*)>(field<void*>(table, 0x14))(value);
}
}

// rts.dll 10011AF0..10011E36.
__declspec(noinline) std::uint32_t __cdecl rts_serialize_profiles_10011af0(std::int32_t identifier, void* volatile file) {
    const char* last_section = rts_profile_initial_section_1002bb14;
    volatile std::uint32_t key[3];
    key[1] = static_cast<std::uint32_t>(identifier);
    key[2] = 0;
    key[0] = reinterpret_cast<std::uintptr_t>(rts_profile_file_table_10025420);
    char output[1024], default_buffer[1024], parsed_buffer[1024];
    auto* tree = rts_profile_file_tree_10010350();
    auto* node = field<void*>(tree, 12);
    void* candidate = nullptr;
    while (node) {
        if (field<std::int32_t>(field<void*>(node, 16), 4) < identifier)
            node = field<void*>(node, 12);
        else {
            candidate = node;
            node = field<void*>(node, 8);
        }
    }
    if (!candidate || identifier < field<std::int32_t>(field<void*>(candidate, 16), 4))
        reinterpret_cast<RtsProfileOpaque*>(tree)->tree_end_100124c0(&candidate);
    tree = rts_profile_file_tree_10010350();
    auto* local_key = reinterpret_cast<RtsProfileOpaque*>(const_cast<std::uint32_t*>(key));
    if (candidate == add(tree, 4)) {
        local_key->destroy_file_key_10010270();
        return 0;
    }
    auto* sections = field<void*>(field<void*>(candidate, 16), 8);
    if (!sections) {
        local_key->destroy_file_key_10010270();
        return 0;
    }
    auto* root = field<void*>(sections, 12);
    auto* section = root ? rts_profile_leftmost_node_100024a0(root) : add(sections, 4);
    if (section != add(sections, 4)) {
        do {
            auto* values = field<void*>(field<void*>(section, 16), 8);
            // Native leaves the section unchanged when its value tree is null.
            if (values) {
                root = field<void*>(values, 12);
                auto* value_node = root ? rts_profile_leftmost_node_100024a0(root) : add(values, 4);
                auto* value_end = add(values, 4);
                while (value_node != value_end) {
                    auto* value = field<void*>(field<void*>(value_node, 16), 0);
                    std::int32_t action;
                    const char* text;
                    if (!field<std::uint8_t>(value, 0x1D) || field<std::int32_t>(value, 0x14) == 3) {
                        const auto mode = profile_equals_default(value) ? 3 : field<std::int32_t>(value, 0x14);
                        if (mode == 3) {
                            action = field<std::int32_t>(value, 0x18);
                            text = profile_text(value, 0x1C, output);
                        } else {
                            action = mode;
                            text = profile_text(value, 0x18, output);
                        }
                    } else {
                        const auto* default_text = profile_text(value, 0x1C, default_buffer);
                        const auto* parsed_text = profile_text(value, 0x20, parsed_buffer);
                        if (!default_text || !parsed_text || rts_compare_profile_names_100180e0(default_text, parsed_text) == 0) {
                            action = field<std::int32_t>(value, 0x18);
                            text = profile_text(value, 0x1C, output);
                        } else {
                            action = field<std::int32_t>(value, 0x14);
                            text = profile_text(value, 0x20, output);
                        }
                    }
                    if (action != 0) {
                        const auto* name = field<const char*>(value, 8);
                        if (rts_compare_profile_names_100180e0(name, last_section) != 0) {
                            last_section = name;
                            rts_profile_printf_100065c0(file, rts_profile_section_format_1002bb18, name);
                        }
                        const auto start = rts_archive_file_position_100060d0(file);
                        rts_profile_printf_100065c0(file, rts_profile_key_format_1002bb24, field<const char*>(value, 12));
                        if (action != 1) rts_profile_printf_100065c0(file, rts_profile_value_format_1002bb28, text);
                        const auto* description = field<const char*>(value, 16);
                        if (description && *reinterpret_cast<const volatile char*>(description)) {
                            auto padding = start - rts_archive_file_position_100060d0(file) + 0x28u;
                            if (static_cast<std::int32_t>(padding) > 0)
                                do { rts_profile_printf_100065c0(file, rts_profile_padding_format_1002bb2c); } while (--padding);
                            rts_profile_printf_100065c0(file, rts_profile_description_format_1002bb30, description);
                        }
                        rts_profile_printf_100065c0(file, rts_profile_newline_format_1002bb38);
                    }
                    value_node = rts_profile_next_node_100024c0(value_node);
                }
                section = rts_profile_next_node_100024c0(section);
            }
        } while (section != add(field<void*>(field<void*>(candidate, 16), 8), 4));
    }
    local_key->destroy_file_key_10010270();
    return 1;
}
}
