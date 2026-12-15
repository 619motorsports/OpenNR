#pragma once

#ifndef _WIN32
#include "../platform/ptr32.h"
#include <type_traits>
#endif

#include "rts_archive_key_tree.h"
#include "rts_directory_operation.h"
#include "rts_tree_lifecycle.h"
#include "rts_native_float_conversion.h"
#include "../network/rts_message_format.h"

namespace nr::physics {

extern std::uint8_t rts_archive_manager_1003ca10[1224];
extern std::uint8_t rts_archive_iterator_1003dee0[];
extern std::uint8_t rts_archive_current_1003dee4[];
extern std::uint8_t rts_archive_directory_mode_1002b3c8[];
extern char rts_archive_extension_1003c200[];
extern char rts_archive_pattern_1003c400[];
extern char rts_archive_log_prefix_1002b414[];
extern char rts_archive_main_name_1002b41c[];
extern std::uint8_t rts_archive_name_suffix_1002b428[];
extern char rts_archive_unspecified_path_1002b434[];
extern char rts_archive_unspecified_name_1002b448[];
extern char rts_archive_log_contents_1002b460[];

std::uint32_t __cdecl rts_archive_enumerate_10008390(std::uint32_t, std::uint32_t);
std::uint32_t __cdecl rts_archive_find_first_10008740(std::uint32_t, std::uint32_t);
std::uint32_t __cdecl rts_archive_find_next_100089d0(std::uint32_t);
std::uint32_t __cdecl rts_archive_name_10009330(char*, std::uint32_t);
void __cdecl rts_archive_log_name_100091f0(void*, const char*);
void __cdecl rts_archive_log_text_10009270(void*, const char*);
std::uint8_t __cdecl rts_archive_log_enabled_10007a50();
std::uint32_t __cdecl rts_archive_is_upper_1001699a(std::int32_t);
std::uint32_t __cdecl rts_archive_read_int16_10006760(void*, void*);
std::uint32_t __cdecl rts_archive_read_uint32_100067e0(void*, void*);
std::uint32_t __cdecl rts_archive_file_position_100060d0(void*);
std::uint32_t __cdecl rts_archive_file_write_10006a80(void*, const void*, std::uint32_t);

// ABI-only receiver. No host manager object or storage extent is inferred.
struct RtsArchiveManagerOpaque {
    void* __thiscall initialize_10009870();
    void __thiscall release_all_100098b0();
    void __thiscall destroy_100098e0();
    void __thiscall reset_10009ff0();
    std::uint32_t __thiscall released_1000a010();
    std::uint32_t __thiscall register_file_10009950(void*, std::uint32_t, const char*, const char*);
    void __thiscall release_file_10009c60(void*);
    void* __thiscall find_file_10009d80(void*);
    void* __thiscall find_name_10009dc0(std::uint32_t, const char*, const char*);
    std::uint32_t __thiscall parse_1000a030(void*, std::uint32_t);
};

namespace archive_detail {
void archive_hash_clear_all();
void archive_hash_clear_tree(void* tree);
void archive_hash_insert_node(void* tree, void* node);
bool archive_hash_lookup_entry(void* record, const char* entry_name, void** out_node);

#ifndef _WIN32
template<class T>
struct Ptr32Slot {
    volatile std::uint32_t* slot;
    T get() const {
        return nr::platform::u32_to_ptr<std::remove_pointer_t<T>>(*slot);
    }
    operator T() const { return get(); }
    explicit operator bool() const { return get() != nullptr; }
    Ptr32Slot& operator=(T value) {
        *slot = nr::platform::ptr_to_u32(value);
        return *this;
    }
    Ptr32Slot& operator=(std::nullptr_t) {
        *slot = 0u;
        return *this;
    }
    Ptr32Slot& operator=(const Ptr32Slot& other) {
        *slot = *other.slot;
        return *this;
    }
    bool operator==(T other) const { return get() == other; }
    bool operator!=(T other) const { return get() != other; }
    bool operator==(std::nullptr_t) const { return get() == nullptr; }
    bool operator!=(std::nullptr_t) const { return get() != nullptr; }
};

template<class T>
auto field(void* object, std::uint32_t offset = 0) -> std::conditional_t<std::is_pointer_v<T>, Ptr32Slot<T>, T volatile&> {
    if constexpr (std::is_pointer_v<T>) {
        return Ptr32Slot<T>{reinterpret_cast<volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(object) + offset)};
    } else {
        return *reinterpret_cast<T volatile*>(reinterpret_cast<std::uintptr_t>(object) + offset);
    }
}
#else
template<class T> T volatile& field(void* object, std::uint32_t offset = 0) {
    return *reinterpret_cast<T volatile*>(reinterpret_cast<std::uintptr_t>(object) + offset);
}
#endif
inline void* add(void* pointer, std::uint32_t offset) {
    return reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(pointer) + offset);
}
inline RtsArchiveKeyOpaque* key(void* pointer) { return reinterpret_cast<RtsArchiveKeyOpaque*>(pointer); }
inline RtsArchiveManagerOpaque* manager() { return reinterpret_cast<RtsArchiveManagerOpaque*>(rts_archive_manager_1003ca10); }
inline void copy_text(void* destination, const void* source) {
    auto* input = const_cast<void*>(source);
    std::uint8_t byte;
    do { byte = field<std::uint8_t>(input); field<std::uint8_t>(destination) = byte; input = add(input, 1); destination = add(destination, 1); } while (byte != 0);
}
inline std::uint32_t length(const void* input) {
    std::uint32_t count = 0;
    auto* text = const_cast<void*>(input);
    if (field<std::uint8_t>(text) != 0) do { ++count; } while (field<std::uint8_t>(text, count) != 0);
    return count;
}
inline void lower_text(void* input, std::uint32_t count) {
    if (static_cast<std::int32_t>(count) <= 0) return;
    do {
        const auto byte = field<std::int8_t>(input);
        if (rts_archive_is_upper_1001699a(byte) != 0) field<std::uint8_t>(input) = static_cast<std::uint8_t>(rts_tolower_10017968(byte));
        input = add(input, 1);
    } while (--count != 0);
}
}
}
