#include "rts_profile_save.h"
#include "physics/rts_archive_file.h"
#include "physics/rts_startup_providers.h"
#include "network/rts_message_format.h"
#include <cstdarg>
#include "rts_profile_defaults.h"

// === src/menus/rts_profile_save.cpp ===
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

// === src/menus/rts_profile_serialize.cpp ===
namespace nr::physics {
using archive_detail::field;
using archive_detail::add;

namespace {
const char* profile_text(void* value, std::uint32_t slot, char* buffer) {
    void* table = field<void*>(value);
    using Text = const char*(__thiscall*)(void*, char*, std::uint32_t);
    return reinterpret_cast<Text>(static_cast<void*>(field<void*>(table, slot)))(value, buffer, 0x400);
}

std::uint8_t profile_equals_default(void* value) {
    void* table = field<void*>(value);
    return reinterpret_cast<std::uint8_t(__thiscall*)(void*)>(static_cast<void*>(field<void*>(table, 0x14)))(value);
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
    void* node = field<void*>(tree, 12);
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
    void* sections = field<void*>(field<void*>(candidate, 16), 8);
    if (!sections) {
        local_key->destroy_file_key_10010270();
        return 0;
    }
    void* root = field<void*>(sections, 12);
    auto* section = root ? rts_profile_leftmost_node_100024a0(root) : add(sections, 4);
    if (section != add(sections, 4)) {
        do {
            void* values = field<void*>(field<void*>(section, 16), 8);
            // Native leaves the section unchanged when its value tree is null.
            if (values) {
                root = field<void*>(values, 12);
                auto* value_node = root ? rts_profile_leftmost_node_100024a0(root) : add(values, 4);
                auto* value_end = add(values, 4);
                while (value_node != value_end) {
                    void* value = field<void*>(field<void*>(value_node, 16), 0);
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
                        const char* name = field<const char*>(value, 8);
                        if (rts_compare_profile_names_100180e0(name, last_section) != 0) {
                            last_section = name;
                            rts_profile_printf_100065c0(file, rts_profile_section_format_1002bb18, name);
                        }
                        const auto start = rts_archive_file_position_100060d0(file);
                        rts_profile_printf_100065c0(file, rts_profile_key_format_1002bb24, field<const char*>(value, 12));
                        if (action != 1) rts_profile_printf_100065c0(file, rts_profile_value_format_1002bb28, text);
                        const char* description = field<const char*>(value, 16);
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

// === src/menus/rts_profile_defaults.cpp ===
namespace nr::physics {
namespace {
#ifndef _WIN32
void* get_next(void* node) {
    return nr::platform::u32_to_ptr<void>(
        *reinterpret_cast<const volatile std::uint32_t*>(static_cast<std::uint8_t*>(node) + 4));
}
void set_next(void* node, void* value) {
    *reinterpret_cast<volatile std::uint32_t*>(static_cast<std::uint8_t*>(node) + 4) =
        nr::platform::ptr_to_u32(value);
}
#else
void* get_next(void* node) {
    return *reinterpret_cast<void* volatile*>(static_cast<std::uint8_t*>(node) + 4);
}
void set_next(void* node, void* value) {
    *reinterpret_cast<void* volatile*>(static_cast<std::uint8_t*>(node) + 4) = value;
}
#endif
}

// rts.dll 10011E40..10011E52. Publish the head before writing its link.
__declspec(noinline) void __cdecl rts_register_profile_defaults_10011e40(void* node) {
    auto* old_head = rts_profile_defaults_head_1004ce88[0];
    rts_profile_defaults_head_1004ce88[0] = node;
    set_next(node, old_head);
}

// rts.dll 10011E60..10011E9B. The removed node retains its next link.
__declspec(noinline) void __cdecl rts_unregister_profile_defaults_10011e60(void* target) {
    auto* head = rts_profile_defaults_head_1004ce88[0];
    void* previous = nullptr;
    for (auto* node = head; node != nullptr; node = get_next(node)) {
        if (node == target) {
            if (node == head) {
                rts_profile_defaults_head_1004ce88[0] = get_next(node);
            } else {
                set_next(previous, get_next(node));
            }
            return;
        }
        previous = node;
    }
}

// rts.dll 10011EA0..10011EBF. Each callback can replace the current node's link.
__declspec(noinline) std::uint32_t __cdecl rts_set_profile_defaults_10011ea0() {
    using Reset = void (__thiscall*)(void*);
    auto* node = rts_profile_defaults_head_1004ce88[0];
    while (node != nullptr) {
#ifndef _WIN32
        auto* table = nr::platform::u32_to_ptr<Reset>(
            *reinterpret_cast<const volatile std::uint32_t*>(node));
#else
        auto* table = *reinterpret_cast<Reset* volatile*>(node);
#endif
        table[1](node);
        node = get_next(node);
    }
    return 1;
}
}
