#include "rts_ptr32_compat.h"
#include "rts_cache_profile.h"
#include "rts_profile_file_open.h"
#include "rts_profile_construction.h"
#include "rts_profile_heap_startup.h"
#include "rts_profile_native_error.h"
#include "rts_tree_lifecycle.h"
#include "menus/rts_profile_save.h"
#include "network/rts_product_startup.h"
#include "network/rts_profile_collection.h"

#ifdef _WIN32
#include <intrin.h>

#if !defined(__clang__) || !defined(_M_IX86)
#error The profile I/O entries require the Clang i686 directory frame profile.
#endif
#endif

struct RtsImagePrefix;
struct RtsImageZero;
extern "C" RtsImagePrefix rts_image_prefix;
extern "C" RtsImageZero rts_image_zero;

namespace nr::physics {

extern "C" const void* const rts_module_string64_table_100253e8[13];
std::uint32_t __cdecl rts_file_seek_end_10006880(std::uint32_t, std::uint32_t);

namespace {

using Word = std::uint32_t;
using Byte = std::uint8_t;
using Profile = nr2003::core::SeriesProfileValue;

#pragma pack(push, 1)
template<class T> struct Field { T value; };
#pragma pack(pop)

template<class T>
volatile T& field(void* object, Word offset = 0) {
    const auto address = reinterpret_cast<std::uintptr_t>(object) + offset;
    return reinterpret_cast<volatile Field<T>*>(address)->value;
}

char* option_storage(Word address) {
    return reinterpret_cast<char*>(&rts_image_zero) + (address - 0x10030000u);
}

const char* option_literal(Word address) {
    return reinterpret_cast<const char*>(&rts_image_prefix) + (address - 0x1002b000u);
}

void* end_node(void* tree) {
    return reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(tree) + 4);
}

void* child_tree(void* node) {
    return field<void*>(field<void*>(node, 16), 8);
}

// 10012000 is the value-tree instantiation of the same end operation as 10012250.
void __fastcall value_tree_end_10012000(void* tree, void*, void** result) {
    *reinterpret_cast<void* volatile*>(result) = end_node(tree);
}

void* first_section(void* tree) {
    if (auto* root = field<void*>(tree, 12)) return rts_profile_leftmost_node_100024a0(root);
    void* end;
    reinterpret_cast<RtsProfileOpaque*>(tree)->section_tree_end_10012250(&end);
    return end;
}

void* first_value(void* tree) {
    if (auto* root = field<void*>(tree, 12)) return rts_profile_leftmost_node_100024a0(root);
    void* end;
    value_tree_end_10012000(tree, nullptr, &end);
    return end;
}

void* find_file_node(std::int32_t identifier, void* tree) {
    void* candidate = nullptr;
    auto* node = field<void*>(tree, 12);
    while (node != nullptr) {
        if (field<std::int32_t>(field<void*>(node, 16), 4) < identifier) {
            node = field<void*>(node, 12);
        } else {
            candidate = node;
            node = field<void*>(node, 8);
        }
    }
    if (candidate == nullptr || identifier < field<std::int32_t>(field<void*>(candidate, 16), 4))
        reinterpret_cast<RtsProfileOpaque*>(tree)->tree_end_100124c0(&candidate);
    return candidate;
}

template<bool clear_found_flag>
void walk_profile_values(void* file, void* sections) {
    auto* section = first_section(sections);
    while (section != end_node(child_tree(file))) {
        auto* values = child_tree(section);
        // Stock only advances the section when it has a value tree.
        if (values != nullptr) {
            auto* node = first_value(values);
            while (node != end_node(child_tree(section))) {
                if constexpr (clear_found_flag) {
                    using SetFound = void (__thiscall*)(Profile*, bool);
                    auto* value = field<Profile*>(field<void*>(node, 16));
                    auto* table = field<void*>(value);
                    field<SetFound>(table, 0x24)(value, false);
                }
                node = rts_profile_next_node_100024c0(node);
            }
            section = rts_profile_next_node_100024c0(section);
        }
    }
}

constexpr std::size_t option_count = 16;
constexpr std::size_t record_size = 192;
constexpr Word option_value = 0xc4;

// The shared 1000E1B0 header constructor uses three unbounded NUL-terminated copies.
char* copy_text(char* destination, const char* source) {
    auto* out = static_cast<volatile char*>(destination);
    auto* in = static_cast<const volatile char*>(source);
    for (;;) {
        const auto byte = *in++;
        *out = byte;
        if (byte == 0) return const_cast<char*>(out);
        ++out;
    }
}

void __fastcall set_option_header_1000e1b0(
    Byte* node, void*, std::int32_t identifier, const char* section, const char* key, const char* description) {
    field<std::int32_t>(node) = identifier;
    copy_text(reinterpret_cast<char*>(node + 4), section);
    copy_text(reinterpret_cast<char*>(node + 0x44), key);
    copy_text(reinterpret_cast<char*>(node + 0x84), description);
}

void construct_option_profile(Byte* node, Profile* profile, std::int32_t identifier) {
    rts_ProfileValue_construct(profile, nullptr, identifier, reinterpret_cast<char*>(node + 4),
        reinterpret_cast<char*>(node + 0x44), reinterpret_cast<char*>(node + 0x84), 2, 2);
}

// 1000E200 inlines the derived integer setup after base registration.
Byte* __fastcall construct_integer_option_1000e200(Byte* node, void*, std::int32_t identifier,
    const char* section, const char* key, const char* description, long initial) {
    set_option_header_1000e1b0(node, nullptr, identifier, section, key, description);
    auto& current = field<long>(node, option_value);
    field<long>(node, 0xc8) = initial;
    current = initial;
    auto* profile = reinterpret_cast<Profile*>(node + 0xcc);
    construct_option_profile(node, profile, identifier);
    field<volatile long*>(profile, 0x22) = &current;
    field<long>(profile, 0x26) = current;
    field<long>(profile, 0x2a) = current;
    field<const void*>(profile) = static_cast<const void*>(&rts_integer_profile_table_10025214);
    return node;
}

// 1000EE20 captures the old pool-slot contents before replacing the two strings.
Byte* __fastcall construct_string_option_1000ee20(Byte* node, void*, std::int32_t identifier,
    const char* section, const char* key, const char* description, const char* initial) {
    set_option_header_1000e1b0(node, nullptr, identifier, section, key, description);
    auto* profile = reinterpret_cast<Profile*>(node + 0x144);
    construct_option_profile(node, profile, identifier);
    auto* current = reinterpret_cast<char*>(node + option_value);
    auto* profile_default = reinterpret_cast<char*>(node + 0x16a);
    field<char*>(profile, 0x22) = current;
    field<const void* const*>(profile) = rts_module_string64_table_100253e8;
    rts_strncpy(profile_default, current, 64);
    rts_strncpy(reinterpret_cast<char*>(node + 0x1aa), profile_default, 64);
    rts_strncpy(current, initial, 64);
    rts_strncpy(reinterpret_cast<char*>(node + 0x104), initial, 64);
    return node;
}

Byte* __cdecl pop_string_option_1000ef40(Word) {
    auto* pool = option_storage(0x10045130);
    auto* node = field<Byte*>(pool);
    if (node != nullptr) field<Byte*>(pool) = field<Byte*>(node);
    return node;
}

Word __fastcall insert_string_option_1000efe0(Byte* collection, void*, Byte* node) {
    const auto count = field<std::int32_t>(collection, 0x40);
    if (count >= static_cast<std::int32_t>(option_count)) return 0;
    field<Byte*>(collection, static_cast<Word>(count) * 4) = node;
    const auto index = field<std::int32_t>(collection, 0x40);
    auto* record = option_storage(0x1004c230) + index * static_cast<std::int32_t>(record_size);
    auto* end = copy_text(record, reinterpret_cast<char*>(node + 4));
    field<std::uint16_t>(end) = field<std::uint16_t>(const_cast<char*>(option_literal(0x1002ba10)));
    end = copy_text(end + 1, reinterpret_cast<char*>(node + 0x44));
    field<std::uint16_t>(end) = field<std::uint16_t>(const_cast<char*>(option_literal(0x1002ba12)));
    copy_text(end + 1, reinterpret_cast<char*>(node + 0x104));
    field<std::int32_t>(collection, 0x40) = index + 1;
    return 1;
}

char* split_option_field(char* text) {
    auto* separator = rts_strchr(text, ':');
    *separator = '\0';
    return separator + 1;
}

void load_core_options(volatile char& loaded, const char* filename) {
    char previous_directory[256];
    if (rts_file_get_directory_10006140(previous_directory) == 0) return;
    if (rts_memory_change_directory_10007ee0(rts_memory_start_directory_10008040()) == 0) return;
    rts_memory_load_profiles_10010b50(0, filename);
    loaded = 1;
    rts_memory_change_directory_10007ee0(previous_directory);
}

} // namespace

// 10010BC0. The public const pointer refers to the parser's writable input.
Word __cdecl rts_profile_load_from_memory_10010bc0(std::int32_t identifier, const char* text) {
    rts_restore_profile_defaults_10010ee0(identifier);
    rts_parse_profile_text_10011790(identifier, const_cast<char*>(text), 0);
    return 1;
}

// 10010BF0. Keep the search key alive until both passes and the named load finish.
Word __cdecl rts_profile_load_with_verification_10010bf0(std::int32_t identifier, const char* filename) {
    volatile Word key[3];
    key[1] = static_cast<Word>(identifier);
    key[2] = 0;
    key[0] = nr::physics::rts_ptr_to_u32(rts_profile_file_table_10025420);
    auto* file = find_file_node(identifier, rts_profile_file_tree_10010350());
    Word result = 0;
    if (file != end_node(rts_profile_file_tree_10010350())) {
        if (auto* sections = child_tree(file)) {
            walk_profile_values<true>(file, sections);
            if (rts_memory_load_profiles_10010b50(identifier, filename) != 0) {
                result = 1;
                // This second traversal does not read or test the found flags.
                walk_profile_values<false>(file, child_tree(file));
            }
        }
    }
    reinterpret_cast<RtsProfileOpaque*>(const_cast<Word*>(key))->destroy_file_key_10010270();
    return result;
}

// 10010E70 is a five-byte tail to the shared serializer.
Word __cdecl rts_profile_save_to_file_10010e70(std::int32_t identifier, void* file) {
    [[clang::musttail]] return rts_serialize_profiles_10011af0(identifier, file);
}

// 10010E80. Modify-open uses the incoming name slot for the resulting file pointer.
__declspec(noinline) Word __cdecl rts_profile_append_10010e80(std::int32_t, const char*) {
    auto* homes = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    if (rts_file_open_modify_10006440(nr::physics::rts_ptr_to_u32(homes + 1), homes[1]) == 0) return 0;
    Word result = 0;
    if (rts_file_seek_end_10006880(homes[1], 0) != 0 &&
        rts_serialize_profiles_10011af0(static_cast<std::int32_t>(homes[0]), reinterpret_cast<void*>(homes[1])) != 0)
        result = 1;
    rts_profile_close_file_10005bf0(reinterpret_cast<void*>(homes[1]));
    return result;
}

// 1000FA60. Return the caller's default on a miss, even if the pool is full.
Word __cdecl rts_profile_get_option_1000fa60(const char* section, const char* key, long* output, long fallback) {
    auto& loaded = field<char>(option_storage(0x1004ce30));
    if (loaded == 0) {
        for (std::size_t i = 0; i < option_count; ++i) {
            auto* record = rts_collection_names_1004b630 + i * record_size;
            if (field<char>(record) == field<char>(option_storage(0x1004ce52))) continue;
            auto* record_key = split_option_field(record);
            const long parsed = nr2003::network::product_atol_10016d2c(split_option_field(record_key));
            if (auto* node = rts_collection_pool_pop_1000e2f0()) {
                rts_collection_insert_1000e390(rts_collection_global_1004b5e8, nullptr,
                    construct_integer_option_1000e200(node, nullptr, 0, record, record_key,
                        option_storage(0x1004ce53), parsed));
            }
        }
        load_core_options(loaded, option_literal(0x1002ba14));
    }
    if (auto* node = rts_collection_find_1000e480(rts_collection_global_1004b5e8, nullptr, section, key)) {
        *output = field<long>(node, option_value);
    } else {
        if (auto* fresh = rts_collection_pool_pop_1000e2f0()) {
            rts_collection_insert_1000e390(rts_collection_global_1004b5e8, nullptr,
                construct_integer_option_1000e200(fresh, nullptr, 0, section, key,
                    option_storage(0x1004ce54), fallback));
        }
        *output = fallback;
    }
    return 1;
}

// 1000FBC0. The bootstrap tests the integer record's first byte, not the string record's.
Word __cdecl rts_profile_get_option_1000fbc0(
    const char* section, const char* key, char* output, const char* fallback, unsigned long count) {
    auto& loaded = field<char>(option_storage(0x1004ce31));
    auto* collection = reinterpret_cast<Byte*>(option_storage(0x1004a510));
    if (loaded == 0) {
        auto* strings = option_storage(0x1004c230);
        for (std::size_t i = 0; i < option_count; ++i) {
            const auto offset = i * record_size;
            if (field<char>(rts_collection_names_1004b630 + offset) == field<char>(option_storage(0x1004ce55)))
                continue;
            auto* record = strings + offset;
            auto* record_key = split_option_field(record);
            const auto* parsed = split_option_field(record_key);
            if (auto* node = pop_string_option_1000ef40(490)) {
                insert_string_option_1000efe0(collection, nullptr,
                    construct_string_option_1000ee20(node, nullptr, 0, record, record_key,
                        option_storage(0x1004ce56), parsed));
            }
        }
        load_core_options(loaded, option_literal(0x1002ba20));
    }
    // Both stock find bodies use the same layout and instructions, except for call displacements.
    auto* node = rts_collection_find_1000e480(collection, nullptr, section, key);
    const char* source = fallback;
    if (node != nullptr) {
        source = reinterpret_cast<const char*>(node + option_value);
    } else if (auto* fresh = pop_string_option_1000ef40(490)) {
        insert_string_option_1000efe0(collection, nullptr,
            construct_string_option_1000ee20(fresh, nullptr, 0, section, key,
                option_storage(0x1004ce57), fallback));
    }
    rts_strncpy(output, source, count);
    return 1;
}

} // namespace nr::physics
