#include "rts_initialized_loader.h"

// === src/physics/rts_initialized_lookup.cpp ===
namespace nr::physics {
namespace {

template<class T>
T field(void* object, std::uint32_t offset) {
    return *reinterpret_cast<T volatile*>(reinterpret_cast<std::uintptr_t>(object) + offset);
}

void* end_node(void* tree) {
    return reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(tree) + 4);
}

}

// rts.dll 100110F0, 130 bytes. The file-tree provider is called twice, and cleanup precedes the final payload read.
void* __cdecl rts_find_profile_file_100110f0(std::int32_t wanted) {
    volatile std::uint32_t key[3];
    key[1] = static_cast<std::uint32_t>(wanted);
    key[2] = 0;
    key[0] = reinterpret_cast<std::uintptr_t>(rts_profile_file_table_10025420);
    auto* tree = rts_profile_file_tree_10010350();
    auto* node = field<void*>(tree, 12);
    void* candidate = nullptr;
    while (node != nullptr) {
        auto* entry = field<void*>(node, 16);
        if (field<std::int32_t>(entry, 4) < wanted)
            node = field<void*>(node, 12);
        else {
            candidate = node;
            node = field<void*>(node, 8);
        }
    }
    if (candidate == nullptr || wanted < field<std::int32_t>(field<void*>(candidate, 16), 4))
        candidate = end_node(tree);
    auto* current_tree = rts_profile_file_tree_10010350();
    auto* local = reinterpret_cast<RtsProfileOpaque*>(const_cast<std::uint32_t*>(key));
    if (candidate == end_node(current_tree)) {
        local->destroy_file_key_10010270();
        return nullptr;
    }
    local->destroy_file_key_10010270();
    return field<void*>(field<void*>(candidate, 16), 8);
}

// rts.dll 10011180, 214 bytes. Preserve nullable-name ordering, actual cleanup, and the pre-cleanup payload capture.
void* __cdecl rts_find_profile_section_10011180(void* tree, const char* wanted) {
    auto* node = field<void*>(tree, 12);
    volatile std::uint32_t key[3];
    key[1] = reinterpret_cast<std::uintptr_t>(wanted);
    key[2] = 0;
    key[0] = reinterpret_cast<std::uintptr_t>(rts_profile_section_table_1002541c);
    void* candidate = nullptr;
    while (node != nullptr) {
        const auto* name = field<const char*>(field<void*>(node, 16), 4);
        const auto less = name == nullptr ? wanted != nullptr :
            wanted != nullptr && rts_compare_profile_names_100180e0(name, wanted) < 0;
        if (less)
            node = field<void*>(node, 12);
        else {
            candidate = node;
            node = field<void*>(node, 8);
        }
    }
    bool matched = candidate != nullptr;
    if (matched) {
        auto* entry = field<void*>(candidate, 16);
        if (wanted == nullptr && field<const char*>(entry, 4) != nullptr)
            matched = false;
        else {
            const auto* name = field<const char*>(entry, 4);
            if (name != nullptr && rts_compare_profile_names_100180e0(wanted, name) < 0)
                matched = false;
        }
    }
    if (!matched)
        reinterpret_cast<RtsProfileOpaque*>(tree)->section_tree_end_10012250(&candidate);
    auto* local = reinterpret_cast<RtsProfileOpaque*>(const_cast<std::uint32_t*>(key));
    if (candidate == end_node(tree)) {
        local->destroy_section_key_10010190();
        return nullptr;
    }
    auto* result = field<void*>(field<void*>(candidate, 16), 8);
    local->destroy_section_key_10010190();
    return result;
}

// rts.dll 10012250, 12 bytes.
void __thiscall RtsProfileOpaque::section_tree_end_10012250(void** output) {
    *reinterpret_cast<void* volatile*>(output) = end_node(this);
}

}

// === src/physics/rts_initialized_value_lookup.cpp ===
namespace nr::physics {
namespace {

struct ProfileValueEntry {
    void* value;
    const char* name;
};

struct ProfileTreeNode {
    std::uint32_t color;
    ProfileTreeNode* parent;
    ProfileTreeNode* left;
    ProfileTreeNode* right;
    ProfileValueEntry* entry;
};

}

// rts.dll 100112A0, 106 bytes.
void* __cdecl rts_find_initialized_value_100112a0(void* tree, const char* name) {
    auto* node = *reinterpret_cast<ProfileTreeNode* const*>(
        reinterpret_cast<const std::uint8_t*>(tree) + 0x0c);
    ProfileTreeNode* candidate = nullptr;

    while (node != nullptr) {
        if (rts_compare_profile_names_100180e0(node->entry->name, name) < 0) {
            node = node->right;
        } else {
            candidate = node;
            node = node->left;
        }
    }

    if (candidate == nullptr) {
        return nullptr;
    }
    if (rts_compare_profile_names_100180e0(name, candidate->entry->name) < 0) {
        return nullptr;
    }
    return candidate->entry->value;
}

}

// === src/physics/rts_initialized_parse.cpp ===
namespace nr::physics {
namespace {

std::uint8_t byte_at(const char* text) {
    return *reinterpret_cast<const volatile std::uint8_t*>(text);
}

bool space(std::uint8_t character) {
    return rts_profile_isspace_10016a3f(static_cast<std::int8_t>(character)) != 0;
}

}

// rts.dll 10011910, 136 bytes. Destructive trimming precedes validation and initialized-tree lookup.
void* __cdecl rts_parse_initialized_section_10011910(void* tree, char* text) {
    if (text == nullptr || byte_at(text) != '[') return nullptr;
    auto* start = text + 1;
    auto character = byte_at(start);
    while (character != 0 && space(character)) {
        character = byte_at(start + 1);
        ++start;
    }
    character = byte_at(start);
    auto* cursor = start;
    auto* last = start;
    while (character != 0) {
        if (character == ']') goto found;
        if (!space(character)) last = cursor;
        character = byte_at(cursor + 1);
        ++cursor;
    }
    if (byte_at(cursor) != ']') return nullptr;
found:
    *reinterpret_cast<volatile std::uint8_t*>(last + 1) = 0;
    if (rts_valid_profile_name_100108b0(start) == 0) return nullptr;
    return rts_find_profile_section_10011180(tree, start);
}

// rts.dll 10011790, 216 bytes. The real tokenizer cursor remains shared with reentrant callbacks.
void __cdecl rts_parse_profile_text_10011790(std::int32_t file_id, char* text, std::uint32_t mode) {
    if (*reinterpret_cast<volatile std::uint8_t*>(&rts_profiles_initialized_1004ce74) == 0) {
        rts_parse_deferred_text_100116c0(file_id, text, mode);
        return;
    }
    auto* tree = rts_find_profile_file_100110f0(file_id);
    if (tree == nullptr) return;
    void* section = nullptr;
    auto* line = rts_strtok_10017b04(text, rts_initialized_first_line_1002bb06);
    while (line != nullptr) {
        auto* comment = line;
        auto character = byte_at(comment);
        while (character != 0) {
            if (character == ';') {
                *reinterpret_cast<volatile std::uint8_t*>(comment) = 0;
                break;
            }
            character = byte_at(comment + 1);
            ++comment;
        }
        const auto skipped = rts_strspn_10017bb0(line, rts_initialized_space_set_1002bb08);
        std::uint32_t length = 0;
        while (byte_at(line + length) != 0) ++length;
        if (skipped != length) {
            auto* content = line + skipped;
            const auto first = byte_at(content);
            if (first != ';') {
                if (first == '[')
                    section = rts_parse_initialized_section_10011910(tree, content);
                else if (section != nullptr)
                    rts_parse_initialized_assignment_10011a50(section, content, mode);
            }
        }
        line = rts_strtok_10017b04(nullptr, rts_initialized_next_line_1002bb10);
    }
}

}

// === src/physics/rts_initialized_assignment.cpp ===
namespace nr::physics {
namespace {

template <typename Fn>
Fn vtable_slot(void* object, std::size_t byte_offset) {
    const auto* vtable = *reinterpret_cast<const std::uint8_t* const*>(object);
    return *reinterpret_cast<const Fn*>(vtable + byte_offset);
}

}

// rts.dll 10011A50, 153 bytes.
void __cdecl rts_parse_initialized_assignment_10011a50(void* section, char* line, std::uint32_t flag) {
    if (line == nullptr) {
        return;
    }
    if (rts_profile_isspace_10016a3f(static_cast<signed char>(*line)) != 0) {
        return;
    }

    char* cursor = line;
    char* last_non_space = line;
    while (*cursor != '\0') {
        if (*cursor == '=') {
            break;
        }
        if (rts_profile_isspace_10016a3f(static_cast<signed char>(*cursor)) == 0) {
            last_non_space = cursor;
        }
        ++cursor;
    }
    if (*cursor != '=') {
        return;
    }

    last_non_space[1] = '\0';
    if (rts_valid_profile_name_100108b0(line) == 0) {
        return;
    }

    void* value = rts_find_initialized_value_100112a0(section, line);
    if (value == nullptr) {
        return;
    }

    using ParseValueFn = void (__thiscall*)(void*, const char*, std::uint8_t);
    using SetFlagFn = void (__thiscall*)(void*, std::uint32_t);
    const std::uint8_t is_zero = static_cast<std::uint8_t>(static_cast<std::uint8_t>(flag) == 0 ? 1 : 0);
    vtable_slot<ParseValueFn>(value, 0x0c)(value, cursor + 1, is_zero);
    vtable_slot<SetFlagFn>(value, 0x24)(value, 1u);
    vtable_slot<SetFlagFn>(value, 0x28)(value, flag);
}

}
