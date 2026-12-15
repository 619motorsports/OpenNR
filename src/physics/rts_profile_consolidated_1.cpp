#include "rts_ptr32_compat.h"
#include "../core/scope_exit.h"
#include "../platform/msvc_alias.h"
#include "rts_profile_default_set.h"
#include "rts_finder_lifecycle.h"
#include "rts_profile.h"
#include <intrin.h>
#include "rts_profile_locale_wrappers.h"
#include "rts_profile_construction.h"
#include "rts_tree_lifecycle.h"
#include "rts_profile_command_line.h"
#include "rts_native_scan.h"
#include "network/rts_message_format.h"
#include "rts_profile_locale.h"
#include "rts_profile_native_error.h"
#include "rts_profile_file_operations.h"
#include <cstring>
#include "rts_profile_selector.h"
#include "rts_profile_thread_allocation.h"
#include "rts_profile_heap_startup.h"
#include "rts_persistent_fields.h"
#include "physics/rts_profile.h"

// === src/physics/rts_profile_default_set.cpp ===
#pragma intrinsic(_AddressOfReturnAddress)
#pragma runtime_checks("", off)
#pragma optimize("", off)

namespace nr::physics {
// RTS 10025424: the complete two-slot abstract interface.
void* const rts_default_set_table_10025424[2] = {
    reinterpret_cast<void*>(&rts_delete_default_set_10012850),
    reinterpret_cast<void*>(&rts_profile_purecall_10016732)
};
// RTS 10012820, 29 bytes. Publish the initialized fields before registration.
__declspec(noinline) RtsProfileDefaultSet* __fastcall rts_construct_default_set_10012820(RtsProfileDefaultSet* value, void*) {
    volatile RtsProfileDefaultSet* view=value;
    view->next=nullptr;
    view->table=rts_default_set_table_10025424;
    rts_register_profile_defaults_10011e40(value);
    return value;
}

// RTS 10012840, 14 bytes. Restore the base table before unregistration.
__declspec(noinline) void __fastcall rts_destroy_default_set_10012840(RtsProfileDefaultSet* value, void*) {
    volatile RtsProfileDefaultSet* view=value;
    view->table=rts_default_set_table_10025424;
    rts_unregister_profile_defaults_10011e60(value);
}

// RTS 10012850, 30 bytes. Read the public delete byte after destruction.
__declspec(noinline) RtsProfileDefaultSet* __fastcall rts_delete_default_set_10012850(RtsProfileDefaultSet* value, void*, std::uint8_t flags) {
#ifndef _WIN32
    rts_destroy_default_set_10012840(value,nullptr);
    if (flags&1u)rts_notrack_delete_10001830(value);
    return value;
#else
    (void)flags;
    auto* flag=reinterpret_cast<volatile std::uint8_t*>(_AddressOfReturnAddress())+4;
    rts_destroy_default_set_10012840(value,nullptr);
    if (*flag&1u)rts_notrack_delete_10001830(value);
    return value;
#endif
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/physics/rts_profile_strncnt.cpp ===
#pragma intrinsic(_ReadWriteBarrier)

namespace nr::physics {

// RTS 1001BFC2..1001BFEC. The NUL path rereads the original source home.
std::uint32_t __cdecl rts_strncnt(const char* string_arg, std::uint32_t count_arg) {
#ifndef _WIN32
    std::uint32_t n = 0;
    while (n < count_arg && string_arg[n] != '\0') ++n;
    return n;
#else
    (void)string_arg; (void)count_arg;
    using Word = std::uint32_t;
    auto* homes = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word count = homes[1];
    Word cursor = homes[0];
    Word remaining = count;
    while (remaining != 0 && *reinterpret_cast<const volatile std::uint8_t*>(cursor) != 0) {
        ++cursor;
        --remaining;
    }
    // Keep the final byte read separate from the loop test.
    _ReadWriteBarrier();
    if (*reinterpret_cast<const volatile std::uint8_t*>(cursor) == 0)
        return cursor - homes[0];
    return count;
#endif
}

}

// === src/physics/rts_profile_locale_wrappers_data.cpp ===
namespace nr::physics {

// rts.dll 0x10025670/0x10025674, actual one-character API probe inputs.
const char rts_locale_probe_a[1] = {'\0'};
const WCHAR rts_locale_probe_w[1] = {0};
NR_ASSERT_LAYOUT_32((sizeof(rts_locale_probe_a) == 1 && sizeof(rts_locale_probe_w) == 2), "Original native probe input extents");

}

// === src/physics/rts_profile_construct.cpp ===
namespace nr::physics {

// RTS 10012760, 77 bytes. Retain public-word reads among receiver stores.

#pragma runtime_checks("", off)
#pragma optimize("gt", on)
__declspec(noinline) nr2003::core::SeriesProfileValue* __fastcall rts_ProfileValue_construct(
    nr2003::core::SeriesProfileValue* self, void*, std::int32_t file_arg, const char* section_arg, const char* key_arg,
    const char* description_arg, std::int32_t first_arg, std::int32_t second_arg) {
#ifndef _WIN32
    auto* const bytes = reinterpret_cast<std::uint8_t*>(self);
    const auto write_u32 = [bytes](std::size_t off, std::uint32_t val) {
        std::memcpy(bytes + off, &val, sizeof(val));
    };
    write_u32(4u, static_cast<std::uint32_t>(file_arg));
    write_u32(8u, nr::physics::rts_ptr_to_u32(section_arg));
    write_u32(12u, nr::physics::rts_ptr_to_u32(key_arg));
    write_u32(16u, nr::physics::rts_ptr_to_u32(description_arg));
    write_u32(20u, static_cast<std::uint32_t>(first_arg));
    write_u32(24u, static_cast<std::uint32_t>(second_arg));
    bytes[28u] = 0;
    bytes[29u] = 0;
    write_u32(30u, 0u);
    write_u32(0u, nr::physics::rts_ptr_to_u32(rts_profile_value_table_100251e8));
    rts_register_profile_10010500(self);
    return self;
#else
    (void)file_arg; (void)section_arg; (void)key_arg; (void)description_arg; (void)first_arg; (void)second_arg;
    using U = std::uint32_t;
    auto* home = reinterpret_cast<const volatile U*>(_AddressOfReturnAddress()) + 1;
    const U address = nr::physics::rts_ptr_to_u32(self);
    const U file = home[0];
    const U key = home[2];
    const U section = home[1];
    *reinterpret_cast<volatile U*>(address + 4u) = file;
    const U description = home[3];
    *reinterpret_cast<volatile U*>(address + 8u) = section;
    const U first = home[4];
    *reinterpret_cast<volatile U*>(address + 12u) = key;
    const U second = home[5];
    *reinterpret_cast<volatile U*>(address + 16u) = description;
    *reinterpret_cast<volatile U*>(address + 20u) = first;
    *reinterpret_cast<volatile U*>(address + 24u) = second;
    *reinterpret_cast<volatile std::uint8_t*>(address + 28u) = 0;
    *reinterpret_cast<volatile std::uint8_t*>(address + 29u) = 0;
    *reinterpret_cast<volatile U*>(address + 30u) = 0;
    *reinterpret_cast<volatile U*>(address) = nr::physics::rts_ptr_to_u32(rts_profile_value_table_100251e8);
    rts_register_profile_10010500(self);
    return self;
#endif
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
}
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/physics/rts_profile_node_allocation.cpp ===
namespace nr::physics {
namespace {
template<class T>
T volatile& field(void* object, std::uint32_t offset) {
    return *reinterpret_cast<T volatile*>(reinterpret_cast<std::uintptr_t>(object) + offset);
}
}

// rts.dll 100027C0, 43 bytes.
void* __thiscall RtsProfileOpaque::allocate_node_100027c0(std::uint32_t size, std::uint32_t, const char*) {
    void* result = nullptr;
    if (rts_memory_allocate_1000c530(&result, size) == 0) {
        return nullptr;
    }
    return result;
}

// rts.dll 100027F0, 16 bytes. The native return is the original ECX pointer.
void* __thiscall RtsProfileOpaque::construct_tree_100027f0() {
    field<std::uint32_t>(this, 0) = 0;
    field<std::uint32_t>(this, 4) = 0;
    field<std::uint32_t>(this, 8) = 0;
    field<std::uint32_t>(this, 12) = 0;
    return this;
}

// rts.dll 1000AB10, 29 bytes.
void* __cdecl rts_profile_allocate_1000ab10(std::uint32_t size, const char*, const char*) {
    void* result = nullptr;
    if (rts_memory_allocate_1000c530(&result, size) == 0) {
        return nullptr;
    }
    return result;
}

// rts.dll 10011F20, 57 bytes. Child and parent links are reloaded after the preceding writes.
void __thiscall RtsProfileOpaque::rotate_left_10011f20() {
    auto* pivot = field<void*>(this, 12);
    const auto moved = field<void*>(pivot, 8);
    field<void*>(this, 12) = moved;
    auto* child = field<void*>(pivot, 8);
    if (child != nullptr)
        field<void*>(child, 4) = this;
    const auto old_parent = field<void*>(this, 4);
    field<void*>(pivot, 4) = old_parent;
    auto* parent = field<void*>(this, 4);
    const auto parent_left = field<void*>(parent, 8);
    if (this == parent_left)
        field<void*>(parent, 8) = pivot;
    else
        field<void*>(parent, 12) = pivot;
    field<void*>(pivot, 8) = this;
    field<void*>(this, 4) = pivot;
}

// rts.dll 10011F60, 57 bytes.
void __thiscall RtsProfileOpaque::rotate_right_10011f60() {
    auto* pivot = field<void*>(this, 8);
    const auto moved = field<void*>(pivot, 12);
    field<void*>(this, 8) = moved;
    auto* child = field<void*>(pivot, 12);
    if (child != nullptr)
        field<void*>(child, 4) = this;
    const auto old_parent = field<void*>(this, 4);
    field<void*>(pivot, 4) = old_parent;
    auto* parent = field<void*>(this, 4);
    const auto parent_left = field<void*>(parent, 8);
    if (this == parent_left)
        field<void*>(parent, 8) = pivot;
    else
        field<void*>(parent, 12) = pivot;
    field<void*>(pivot, 12) = this;
    field<void*>(this, 4) = pivot;
}

// rts.dll 100124C0, 12 bytes. EAX returns the supplied output pointer.
void** __thiscall RtsProfileOpaque::tree_end_100124c0(void** output) {
    *reinterpret_cast<void* volatile*>(output) = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(this) + 4);
    return output;
}

// rts.dll 10012680, 27 bytes. Capture the input value after all four base-node stores.
void* __thiscall RtsProfileOpaque::construct_node_10012680(void** value) {
    field<std::uint32_t>(this, 0) = 0;
    field<std::uint32_t>(this, 4) = 0;
    field<std::uint32_t>(this, 8) = 0;
    field<std::uint32_t>(this, 12) = 0;
    const auto entry = *reinterpret_cast<void* volatile*>(value);
    field<void*>(this, 16) = entry;
    return this;
}

}

// === src/physics/rts_profile_command_line.cpp ===
namespace nr::physics {

// rts.dll 10011410, 352 bytes. Each scan retains its own native format and output slots.
void __cdecl rts_profile_command_line_10011410(std::int32_t identifier) {
    auto* command = GetCommandLineA();
    if (command == nullptr) return;
    std::uint32_t length = 0;
    while (*reinterpret_cast<volatile std::uint8_t*>(command + length) != 0) ++length;
    if (length == 0) return;
    auto* option = rts_profile_find_marker_100172d0(command, rts_command_first_marker_1002bab4);
    if (option == nullptr) return;
    const auto wanted = *reinterpret_cast<volatile std::int32_t*>(&identifier);
    char option_format[64];
    char file_format[64];
    char option_text[1024];
    char filename[1024];
    std::int32_t option_id;
    std::int32_t file_id;
    void* file;
    do {
        ++option;
        if (rts_profile_compare_prefix_10018240(rts_command_option_prefix_1002bab8, option, 3) == 0) {
            nr2003::network::rts_format_buffer_100166e0(option_format, rts_command_option_format_1002babc, 1023);
            if (rts_sscanf_10016938(option, option_format, &option_id, option_text) == 2) {
                const auto current = *reinterpret_cast<volatile std::int32_t*>(&option_id);
                if (current == wanted) rts_profile_command_option_10011570(current, option_text);
            }
        } else if (rts_profile_compare_prefix_10018240(rts_command_file_prefix_1002bad0, option, 3) == 0) {
            nr2003::network::rts_format_buffer_100166e0(file_format, rts_command_file_format_1002bad4, 1023);
            if (rts_sscanf_10016938(option, file_format, &file_id, filename) == 2 &&
                *reinterpret_cast<volatile std::int32_t*>(&file_id) == wanted &&
                rts_profile_open_read_10008340(&file, filename) != 0) {
                auto* input = *reinterpret_cast<void* volatile*>(&file);
                const auto current = *reinterpret_cast<volatile std::int32_t*>(&file_id);
                rts_profile_load_file_10011380(current, input, 1);
                rts_profile_close_file_10005bf0(*reinterpret_cast<void* volatile*>(&file));
            }
        }
        option = rts_profile_find_marker_100172d0(option, rts_command_next_marker_1002bae6);
    } while (option != nullptr);
}

}

// === src/physics/rts_profile_command_option.cpp ===
namespace nr::physics {
namespace {

std::uint32_t length(const char* text) {
    std::uint32_t bytes = 0;
    while (*reinterpret_cast<const volatile std::uint8_t*>(text + bytes) != 0) ++bytes;
    return bytes;
}

void append(char* output, const char* text) {
    const auto bytes = length(text) + 1u;
    auto* target = output + length(output);
    std::uint32_t offset = 0;
    for (auto words = bytes >> 2; words != 0; --words, offset += 4)
        *reinterpret_cast<volatile std::uint32_t*>(target + offset) =
            *reinterpret_cast<const volatile std::uint32_t*>(text + offset);
    for (auto tail = bytes & 3; tail != 0; --tail, ++offset)
        *reinterpret_cast<volatile std::uint8_t*>(target + offset) =
            *reinterpret_cast<const volatile std::uint8_t*>(text + offset);
}

}

// rts.dll 10011570, 326 bytes. The actual tokenizer cursor remains shared with nested profile parsing.
void __cdecl rts_profile_command_option_10011570(std::int32_t identifier, char* text) {
    char output[1024];
    auto* section = rts_strtok_10017b04(text, rts_command_section_delimiter_1002bae8);
    if (section == nullptr) return;
    const auto section_bytes = length(section) + 2u;
    if (static_cast<std::int32_t>(section_bytes) > 1023) return;
    nr2003::network::rts_format_buffer_100166e0(output, rts_command_section_format_1002baec, section);
    auto remaining = 1023u - section_bytes;
    auto* key = rts_strtok_10017b04(nullptr, rts_command_key_delimiter_1002baf2);
    if (key == nullptr) return;
    const auto key_bytes = length(key) + 1u;
    if (static_cast<std::int32_t>(key_bytes) > static_cast<std::int32_t>(remaining)) return;
    append(output, key);
    auto* end = output + length(output);
    const auto separator = *reinterpret_cast<volatile std::uint16_t*>(rts_command_assignment_separator_1002baf6);
    remaining -= key_bytes;
    *reinterpret_cast<volatile std::uint16_t*>(end) = separator;
    auto* value = rts_strtok_10017b04(nullptr, rts_command_value_delimiter_1002baf4);
    const auto value_bytes = value != nullptr ? length(value) : 0u;
    if (static_cast<std::int32_t>(value_bytes) > static_cast<std::int32_t>(remaining)) return;
    if (static_cast<std::int32_t>(value_bytes) > 0) append(output, value);
    const auto current = *reinterpret_cast<volatile std::int32_t*>(&identifier);
    rts_parse_profile_text_10011790(current, output, 1);
}

}

// === src/physics/rts_profile_command_strings.cpp ===
#pragma intrinsic(_InterlockedIncrement, _InterlockedDecrement)

namespace nr::physics {
namespace {

std::uint8_t byte_at(const char* text) {
    return *reinterpret_cast<const volatile std::uint8_t*>(text);
}

}

// rts.dll 100172D0, 58 bytes. The local bitmap contains exactly 256 bits.
char* __cdecl rts_profile_find_marker_100172d0(const char* text, const char* accepted) {
    std::uint32_t bits[8]{};
    for (;;) {
        const auto character = byte_at(accepted);
        if (character == 0) break;
        ++accepted;
        bits[character >> 5] |= 1u << (character & 31);
    }
    for (;;) {
        const auto character = byte_at(text);
        if (character == 0) return nullptr;
        ++text;
        if ((bits[character >> 5] & (1u << (character & 31))) != 0) return const_cast<char*>(text - 1);
    }
}

// rts.dll 10018240, 257 bytes. Locale conversion retains each complete DWORD between low-byte reloads.
std::int32_t __cdecl rts_profile_compare_prefix_10018240(const char* first, const char* second, std::uint32_t count) {
    if (count == 0) return 0;
    if (*reinterpret_cast<volatile std::uint32_t*>(rts_profile_locale_ids_10058c1c + 2) == 0) {
        for (;;) {
            auto left = byte_at(first);
            auto right = byte_at(second);
            if (left == 0 || right == 0) return left == right ? 0 : left < right ? -1 : 1;
            ++first;
            ++second;
            if (left >= 'A' && left <= 'Z') left += 32;
            if (right >= 'A' && right <= 'Z') right += 32;
            if (left != right) return left < right ? -1 : 1;
            if (--count == 0) return 0;
        }
    }
    auto* readers = reinterpret_cast<volatile long*>(&rts_profile_locale_readers_10059254);
    _InterlockedIncrement(readers);
    const auto locked = *reinterpret_cast<volatile std::int32_t*>(&rts_profile_locale_writers_10059250) > 0;
    if (locked) {
        _InterlockedDecrement(readers);
        rts_profile_lock_1001a7ec(19);
    }
    std::uint32_t left = 0;
    std::uint32_t right = 0;
    std::int32_t result;
    for (;;) {
        left = (left & 0xffffff00u) | byte_at(first);
        right = (right & 0xffffff00u) | byte_at(second);
        if (left == 0 || right == 0) {
            result = left == right ? 0 : left < right ? -1 : 1;
            break;
        }
        ++first;
        ++second;
        right = static_cast<std::uint32_t>(rts_profile_tolower_100179d7(static_cast<std::int32_t>(right)));
        left = static_cast<std::uint32_t>(rts_profile_tolower_100179d7(static_cast<std::int32_t>(left)));
        if (left != right) {
            result = left < right ? -1 : 1;
            break;
        }
        if (--count == 0) {
            result = 0;
            break;
        }
    }
    if (locked) rts_profile_unlock_1001a84d(19);
    else _InterlockedDecrement(readers);
    return result;
}

// RTS 10002FD0. Trim a copied string without changing the source.
void __cdecl rts_parse_string_10002fd0(char* source, char* destination, std::uint32_t capacity) {
    if (!source || !destination) return;
    for (;;) {
        const auto next = byte_at(source);
        if (next == 0 || rts_profile_isspace_10016a3f(static_cast<std::int8_t>(next)) == 0) break;
        ++source;
    }

    rts_strncpy(destination, source, capacity);
    const auto terminator = reinterpret_cast<std::uintptr_t>(destination) + capacity - 1u;
    *reinterpret_cast<volatile char*>(terminator) = '\0';

    std::uint32_t length = 0;
    while (byte_at(destination + length) != 0) ++length;
    for (auto index = static_cast<std::int32_t>(length - 1u); index >= 0; --index) {
        auto* const byte = destination + index;
        if (rts_profile_isspace_10016a3f(static_cast<std::int8_t>(byte_at(byte))) == 0) break;
        *static_cast<volatile char*>(byte) = '\0';
    }
}

}

// === src/physics/rts_profile_file_dispatch.cpp ===
namespace nr::physics {
namespace {

struct FileArguments {
    void* volatile first;
    void* volatile second;
    void* volatile third;
    void* volatile fourth;
    volatile std::uint32_t operation;
};
NR_ASSERT_LAYOUT_32((sizeof(FileArguments) == 20), "");
NR_ASSERT_LAYOUT_32((offsetof(FileArguments, operation) == 16), "");

struct ReadScratch {
    std::uint32_t result;
    std::uint32_t arguments[5];
};
NR_ASSERT_LAYOUT_32((sizeof(ReadScratch) == 24), "");
NR_ASSERT_LAYOUT_32((offsetof(ReadScratch, arguments) == 4), "");

}

__declspec(noinline) std::uint32_t __cdecl profile_close_slow(void* file) {
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_dispatch_enabled_1002bb98))() != 1) {
        (*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_unavailable_1002bb94))();
        return 0;
    }
    ReadScratch scratch;
    scratch.arguments[0] = reinterpret_cast<std::uintptr_t>(&file);
    scratch.arguments[4] = 6;
    scratch.arguments[1] = 0;
    scratch.arguments[2] = 0;
    scratch.arguments[3] = 0;
    (*reinterpret_cast<RtsMemoryDispatch volatile*>(&rts_memory_dispatch_1002bba0))(
        rts_directory_operation_10005290, reinterpret_cast<void**>(&scratch.result), scratch.arguments);
    return *reinterpret_cast<volatile std::uint32_t*>(&scratch.result);
}

// rts.dll 10005BF0, 101 bytes.
std::uint32_t __cdecl rts_profile_close_file_10005bf0(void* file) {
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_direct_enabled_1002bb9c))() == 1) {
        return rts_profile_close_direct_10005640(file);
    }
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_dispatch_enabled_1002bb98))() != 1) {
        (*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_unavailable_1002bb94))();
        return 0;
    }
    FileArguments arguments;
    arguments.first = &file;
    arguments.second = nullptr;
    arguments.third = nullptr;
    arguments.fourth = nullptr;
    arguments.operation = 6;
    void* result = nullptr;
    (*reinterpret_cast<RtsMemoryDispatch volatile*>(&rts_memory_dispatch_1002bba0))(
        rts_directory_operation_10005290, &result, reinterpret_cast<std::uint32_t*>(&arguments));
    return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(result));
}

// rts.dll 10006680, 111 code bytes in two ranges.
std::uint32_t __cdecl rts_profile_read_file_10006680(void* file, void* output, std::uint32_t size) {
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_direct_enabled_1002bb9c))() == 1) {
        return rts_profile_read_direct_10005ab0(file, output, size);
    }
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_dispatch_enabled_1002bb98))() != 1) {
        (*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_unavailable_1002bb94))();
        return 0;
    }
    FileArguments arguments;
    arguments.first = &file;
    arguments.second = &output;
    arguments.third = &size;
    arguments.fourth = nullptr;
    arguments.operation = 0x17;
    void* result = nullptr;
    (*reinterpret_cast<RtsMemoryDispatch volatile*>(&rts_memory_dispatch_1002bba0))(
        rts_directory_operation_10005290, &result, reinterpret_cast<std::uint32_t*>(&arguments));
    return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(result));
}

// rts.dll 100069F0, 101 bytes in two ranges. The native size result remains a complete DWORD.
std::uint32_t __cdecl rts_profile_file_size_100069f0(void* file) {
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_direct_enabled_1002bb9c))() == 1)
        return rts_profile_size_direct_10005b20(*reinterpret_cast<void* volatile*>(&file));
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_dispatch_enabled_1002bb98))() != 1) {
        (*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_unavailable_1002bb94))();
        return 0;
    }
    FileArguments arguments;
    arguments.first = &file;
    arguments.operation = 28;
    arguments.second = nullptr;
    arguments.third = nullptr;
    arguments.fourth = nullptr;
    void* result;
    (*reinterpret_cast<RtsMemoryDispatch volatile*>(&rts_memory_dispatch_1002bba0))(
        rts_directory_operation_10005290, &result, reinterpret_cast<std::uint32_t*>(&arguments));
    return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(result));
}

}

// === src/physics/rts_profile_file_direct.cpp ===
namespace nr::physics {
namespace {

void* method(void* file, std::uint32_t offset) {
    auto* table = *reinterpret_cast<void* volatile*>(file);
    return *reinterpret_cast<void* volatile*>(reinterpret_cast<std::uintptr_t>(table) + offset);
}

}

// RTS 10005640, 32 bytes.
std::uint32_t __cdecl rts_profile_close_direct_10005640(void* file) {
    using CloseFn = std::uint32_t (__thiscall*)(void*);
    using DeleteFn = void (__thiscall*)(void*, std::uint32_t);
    const std::uint32_t result = reinterpret_cast<CloseFn>(method(file, 4))(file);
    if (result == 1) {
        reinterpret_cast<DeleteFn>(method(file, 0))(file, result);
    }
    return result;
}

// rts.dll 10005AB0, 20 bytes.
std::uint32_t __cdecl rts_profile_read_direct_10005ab0(void* file, void* output, std::uint32_t size) {
    using ReadFn = std::uint32_t (__thiscall*)(void*, void*, std::uint32_t);
    return reinterpret_cast<ReadFn>(method(file, 8))(file, output, size);
}

// rts.dll 10005B20, 9 bytes. The actual size callback occupies virtual slot 0x24.
std::uint32_t __cdecl rts_profile_size_direct_10005b20(void* file) {
    using Size = std::uint32_t (__thiscall*)(void*);
    auto* input = *reinterpret_cast<void* volatile*>(&file);
    return reinterpret_cast<Size>(method(input, 36))(input);
}

}

// === src/physics/rts_profile_default_construct.cpp ===
namespace nr::physics {

// rts.dll 0x10002e80, ProfileValue::ProfileValue without registration.
nr2003::core::SeriesProfileValue* __fastcall rts_ProfileValue_default_construct(
    nr2003::core::SeriesProfileValue* value, void*) {
    auto* bytes = reinterpret_cast<unsigned char*>(value);
#ifndef _WIN32
    const std::uint32_t zero = 0u;
    std::memcpy(bytes + 0x08, &zero, sizeof(zero));
    std::memcpy(bytes + 0x0c, &zero, sizeof(zero));
    std::memcpy(bytes + 0x10, &zero, sizeof(zero));
    bytes[0x1c] = 0;
    bytes[0x1d] = 0;
    std::memcpy(bytes + 0x1e, &zero, sizeof(zero));
#else
    *reinterpret_cast<const char**>(bytes + 0x08) = nullptr;
    *reinterpret_cast<const char**>(bytes + 0x0c) = nullptr;
    *reinterpret_cast<const char**>(bytes + 0x10) = nullptr;
    bytes[0x1c] = 0;
    bytes[0x1d] = 0;
    *reinterpret_cast<nr2003::core::SeriesProfileValue**>(bytes + 0x1e) = nullptr;
#endif
    value->table = reinterpret_cast<void**>(const_cast<std::uint32_t*>(rts_profile_value_table_100251e8));
    return value;
}

}

// === src/physics/rts_profile_manager_begin.cpp ===
namespace nr::physics {

// rts.dll 0x100103b0, ProfileManager::Begin.
void __cdecl rts_ProfileManager_Begin() {
#ifndef _WIN32
    return;
#else
    if (rts_profiles_initialized_1004ce74 != 0) return;
    rts_profiles_initializing_1004ce75 = 1;
    auto* value = *rts_profile_deferred_head_10010340();
    while (value != nullptr) {
        rts_register_profile_10010500(value);
        value = value->next_value_rts_10002f40();
    }
    rts_profiles_initializing_1004ce75 = 0;
    rts_profiles_initialized_1004ce74 = 1;
#endif
}

}

// === src/physics/rts_profile_value_setters.cpp ===
namespace nr2003::core {

// rts.dll 0x10002ea0, 10 bytes. The original stores only the low argument byte.
void __thiscall SeriesProfileValue::set_found_in_file_rts_10002ea0(bool found) {
    reinterpret_cast<std::uint8_t*>(this)[0x1c] = found;
}

// rts.dll 0x10002eb0, 10 bytes.
void __thiscall SeriesProfileValue::set_found_on_command_line_rts_10002eb0(bool found) {
    reinterpret_cast<std::uint8_t*>(this)[0x1d] = found;
}

// Keep the original flag setters above under their existing compiler settings.
#pragma optimize("gty", on)
#pragma runtime_checks("", off)
#pragma intrinsic(memcpy)

// rts.dll 0x10002ec0..0x10002f40: each body is a single load and RET.
// Copies avoid typed access to packed storage, including the pointer at +0x1e.
std::int32_t __thiscall SeriesProfileValue::file_id_rts_10002ec0() const {
    std::int32_t value;
    std::memcpy(&value, reinterpret_cast<const std::uint8_t*>(this) + 0x04, sizeof(value));
    return value;
}

const char* __thiscall SeriesProfileValue::section_name_rts_10002ed0() const {
#ifndef _WIN32
    std::uint32_t token = 0;
    std::memcpy(&token, reinterpret_cast<const std::uint8_t*>(this) + 0x08, sizeof(token));
    return nr::platform::u32_to_ptr<const char>(token);
#else
    const char* value;
    std::memcpy(&value, reinterpret_cast<const std::uint8_t*>(this) + 0x08, sizeof(value));
    return value;
#endif
}

const char* __thiscall SeriesProfileValue::key_name_rts_10002ee0() const {
#ifndef _WIN32
    std::uint32_t token = 0;
    std::memcpy(&token, reinterpret_cast<const std::uint8_t*>(this) + 0x0c, sizeof(token));
    return nr::platform::u32_to_ptr<const char>(token);
#else
    const char* value;
    std::memcpy(&value, reinterpret_cast<const std::uint8_t*>(this) + 0x0c, sizeof(value));
    return value;
#endif
}

const char* __thiscall SeriesProfileValue::comment_rts_10002ef0() const {
#ifndef _WIN32
    std::uint32_t token = 0;
    std::memcpy(&token, reinterpret_cast<const std::uint8_t*>(this) + 0x10, sizeof(token));
    return nr::platform::u32_to_ptr<const char>(token);
#else
    const char* value;
    std::memcpy(&value, reinterpret_cast<const std::uint8_t*>(this) + 0x10, sizeof(value));
    return value;
#endif
}

std::int32_t __thiscall SeriesProfileValue::value_option_rts_10002f00() const {
    std::int32_t value;
    std::memcpy(&value, reinterpret_cast<const std::uint8_t*>(this) + 0x14, sizeof(value));
    return value;
}

std::int32_t __thiscall SeriesProfileValue::default_option_rts_10002f10() const {
    std::int32_t value;
    std::memcpy(&value, reinterpret_cast<const std::uint8_t*>(this) + 0x18, sizeof(value));
    return value;
}

// Original boolean exports use AL. Preserve every byte and leave upper EAX alone.
std::uint8_t __thiscall SeriesProfileValue::found_in_file_rts_10002f20() const {
    return reinterpret_cast<const std::uint8_t*>(this)[0x1c];
}

std::uint8_t __thiscall SeriesProfileValue::found_on_command_line_rts_10002f30() const {
    return reinterpret_cast<const std::uint8_t*>(this)[0x1d];
}

SeriesProfileValue* __thiscall SeriesProfileValue::next_value_rts_10002f40() const {
#ifndef _WIN32
    std::uint32_t token = 0;
    std::memcpy(&token, reinterpret_cast<const std::uint8_t*>(this) + 0x1e, sizeof(token));
    return nr::platform::u32_to_ptr<SeriesProfileValue>(token);
#else
    SeriesProfileValue* value;
    std::memcpy(&value, reinterpret_cast<const std::uint8_t*>(this) + 0x1e, sizeof(value));
    return value;
#endif
}

#pragma runtime_checks("", restore)
#pragma optimize("", on)

}
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/physics/rts_profile_value_delete.cpp ===
namespace nr2003::core {

// rts.dll 0x10002f50, 34 bytes. This is the native scalar deleting destructor.
SeriesProfileValue* __thiscall SeriesProfileValue::delete_rts_10002f50(std::uint8_t flags) {
    destroy_rts_10012810();
    if ((flags & 1) != 0 && this != nullptr) {
        nr::physics::rts_memory_free_1000c5b0(this);
    }
    return this;
}

}

// === src/physics/rts_profile_name_classifiers.cpp ===
namespace nr::physics {

// rts.dll 0x10016a67, 40 bytes. The native fallback reads one BYTE without an input mask.
std::int32_t __cdecl rts_profile_ispunct_10016a67(std::int32_t character) {
    if (*reinterpret_cast<volatile std::int32_t*>(&rts_profile_multibyte_width_1002c83c) > 1)
        return rts_isctype(character, 0x10);
    auto* table = *reinterpret_cast<std::uint16_t* volatile*>(&rts_profile_character_pointer_1002c630);
    const auto address = reinterpret_cast<std::uintptr_t>(table) + std::uint32_t(character) * 2;
    return *reinterpret_cast<const volatile std::uint8_t*>(address) & 0x10;
}

// rts.dll 0x10016abd, 46 bytes. Unlike the other two classifiers, this fallback reads a WORD.
std::int32_t __cdecl rts_profile_isprint_10016abd(std::int32_t character) {
    if (*reinterpret_cast<volatile std::int32_t*>(&rts_profile_multibyte_width_1002c83c) > 1)
        return rts_isctype(character, 0x157);
    auto* table = *reinterpret_cast<std::uint16_t* volatile*>(&rts_profile_character_pointer_1002c630);
    const auto address = reinterpret_cast<std::uintptr_t>(table) + std::uint32_t(character) * 2;
    return *reinterpret_cast<const volatile std::uint16_t*>(address) & 0x157;
}

// rts.dll 0x10016b19, 40 bytes. Retain the signed width comparison and BYTE mask.
std::int32_t __cdecl rts_profile_iscntrl_10016b19(std::int32_t character) {
    if (*reinterpret_cast<volatile std::int32_t*>(&rts_profile_multibyte_width_1002c83c) > 1)
        return rts_isctype(character, 0x20);
    auto* table = *reinterpret_cast<std::uint16_t* volatile*>(&rts_profile_character_pointer_1002c630);
    const auto address = reinterpret_cast<std::uintptr_t>(table) + std::uint32_t(character) * 2;
    return *reinterpret_cast<const volatile std::uint8_t*>(address) & 0x20;
}

}

// === src/physics/rts_profile_compare_span.cpp ===
namespace nr::physics {

// rts.dll 0x10016900, CRT strncmp.
std::int32_t __cdecl rts_strncmp(const char* first, const char* second, std::uint32_t count) {
    std::uint32_t length = 0;
    while (length < count) {
        if (first[length++] == '\0') break;
    }
    for (std::uint32_t index = 0; index < length; ++index) {
        const auto left = static_cast<unsigned char>(first[index]);
        const auto right = static_cast<unsigned char>(second[index]);
        if (left != right) return left < right ? -1 : 1;
    }
    return 0;
}

}

// === src/physics/rts_profile_find_text.cpp ===
namespace nr::physics {

// rts.dll 0x100178e0, CRT strstr.
char* __cdecl rts_strstr(const char* text, const char* pattern) {
    if (pattern[0] == '\0') return const_cast<char*>(text);
    if (pattern[1] == '\0') return rts_strchr(text, static_cast<unsigned char>(pattern[0]));

    for (const char* candidate = text;; ++candidate) {
        if (*candidate == '\0') return nullptr;
        if (candidate[0] != pattern[0] || candidate[1] != pattern[1]) continue;
        const char* source = candidate + 2;
        const char* match = pattern + 2;
        for (;;) {
            if (match[0] == '\0') return const_cast<char*>(candidate);
            if (source[0] != match[0]) break;
            if (match[1] == '\0') return const_cast<char*>(candidate);
            if (source[1] != match[1]) break;
            source += 2;
            match += 2;
        }
    }
}

}

// === src/physics/rts_profile_parse_integer.cpp ===
namespace nr::physics {

// rts.dll 0x10021a31, CRT strtol.
std::int32_t __cdecl rts_strtol(const char* text, char** end, std::int32_t base) {
    return rts_strtoxl(text, end, base, 0);
}

}

// === src/physics/rts_profile_parse_integer_flags.cpp ===
namespace nr::physics {

// rts.dll 0x10021a48, CRT strtoxl.
std::int32_t __cdecl rts_strtoxl(const char* text, char** end, std::int32_t base, std::uint32_t flags) {
    constexpr std::uint32_t unsignedResult = 1;
    constexpr std::uint32_t negative = 2;
    constexpr std::uint32_t overflow = 4;
    constexpr std::uint32_t digits = 8;
    const auto classify = [](unsigned char value, std::int32_t mask) {
        if (rts_profile_multibyte_width_1002c83c > 1) return rts_isctype(value, mask);
        return std::int32_t(rts_profile_character_pointer_1002c630[value] & mask);
    };

    const char* cursor = text;
    auto value = static_cast<unsigned char>(*cursor);
    while (classify(value, 8) != 0) value = static_cast<unsigned char>(*++cursor);
    if (value == '-' || value == '+') {
        if (value == '-') flags |= negative;
        value = static_cast<unsigned char>(*++cursor);
    }
    if (base < 0 || base == 1 || base > 36) {
        if (end != nullptr) *end = const_cast<char*>(text);
        return 0;
    }
    if (base == 0) {
        base = value != '0' ? 10 : (cursor[1] == 'x' || cursor[1] == 'X' ? 16 : 8);
    }
    if (base == 16 && value == '0' && (cursor[1] == 'x' || cursor[1] == 'X')) {
        cursor += 2;
        value = static_cast<unsigned char>(*cursor);
    }

    const auto radix = static_cast<std::uint32_t>(base);
    const auto limit = 0xffffffffU / radix;
    const auto remainder = 0xffffffffU % radix;
    std::uint32_t result = 0;
    for (;;) {
        std::uint32_t digit;
        if (classify(value, 4) != 0) {
            digit = static_cast<std::uint32_t>(static_cast<signed char>(value) - '0');
        } else {
            if (classify(value, 0x103) == 0) break;
            digit = static_cast<std::uint32_t>(rts_toupper(static_cast<signed char>(value))) - 55;
        }
        if (digit >= radix) break;
        flags |= digits;
        if (result > limit || (result == limit && digit > remainder)) {
            flags |= overflow;
        } else {
            result = result * radix + digit;
        }
        value = static_cast<unsigned char>(*++cursor);
    }

    if ((flags & digits) == 0) {
        if (end != nullptr) cursor = text;
        result = 0;
    } else if ((flags & overflow) != 0 ||
               ((flags & unsignedResult) == 0 &&
                result > ((flags & negative) != 0 ? 0x80000000U : 0x7fffffffU))) {
        *rts_errno() = 34;
        result = (flags & unsignedResult) != 0 ? 0xffffffffU :
                 ((flags & negative) != 0 ? 0x80000000U : 0x7fffffffU);
    }
    if (end != nullptr) *end = const_cast<char*>(cursor);
    if ((flags & negative) != 0) result = 0U - result;
    return static_cast<std::int32_t>(result);
}

}

// === src/physics/rts_profile_toupper.cpp ===
#ifdef _WIN32
#undef InterlockedIncrement
#undef InterlockedDecrement
extern "C" __declspec(dllimport) LONG WINAPI InterlockedIncrement(volatile LONG*);
extern "C" __declspec(dllimport) LONG WINAPI InterlockedDecrement(volatile LONG*);
#endif

namespace nr::physics {

// rts.dll 0x1001779e, CRT toupper.
std::int32_t __cdecl rts_toupper(std::int32_t character) {
    if (rts_profile_locale_ids_10058c1c[2] == 0) {
        return character >= 'a' && character <= 'z' ? character - 32 : character;
    }
    auto* readers = reinterpret_cast<volatile LONG*>(&rts_profile_locale_readers_10059254);
    InterlockedIncrement(readers);
    const bool locked = rts_profile_locale_writers_10059250 != 0;
    if (locked) {
        InterlockedDecrement(readers);
        rts_profile_lock_1001a7ec(19);
    }
    const auto result = rts_toupper_lk(character);
    if (locked) rts_profile_unlock_1001a84d(19);
    else InterlockedDecrement(readers);
    return result;
}

}

// === src/physics/rts_profile_toupper_locale.cpp ===
namespace nr::physics {

// rts.dll 0x1001780d, CRT toupper_lk.
std::int32_t __cdecl rts_toupper_lk(std::int32_t character) {
    const auto locale = rts_profile_locale_ids_10058c1c[2];
    if (locale == 0) {
        return character >= 'a' && character <= 'z' ? character - 32 : character;
    }
    if (character < 256) {
        const auto lower = rts_profile_multibyte_width_1002c83c > 1 ?
            rts_isctype(character, 2) : (rts_profile_character_pointer_1002c630[character] & 2);
        if (lower == 0) return character;
    }

    const auto high = static_cast<unsigned char>(static_cast<std::uint32_t>(character) >> 8);
    const bool leadByte = (rts_profile_character_pointer_1002c630[high] & 0x8000) != 0;
    char input[3];
    input[0] = static_cast<char>(leadByte ? high : character);
    input[1] = leadByte ? static_cast<char>(character) : '\0';
    input[2] = '\0';
    char output[3];
    const auto length = rts_crtLCMapStringA(locale, 0x200, input, leadByte ? 2 : 1,
                                                     output, 3, 0, 1);
    if (length == 0) return character;
    const auto first = static_cast<unsigned char>(output[0]);
    if (length == 1) return first;
    return first | (std::uint32_t(static_cast<unsigned char>(output[1])) << 8);
}

}

// === src/physics/rts_profile_errno.cpp ===
namespace nr::physics {

// rts.dll 0x1001a9a4, CRT errno address.
std::int32_t* __cdecl rts_errno() {
    return static_cast<std::int32_t*>(rts_getptd()) + 2;
}

}

// === src/physics/rts_profile_get_thread_data.cpp ===
namespace nr::physics {

// rts.dll 0x1001c072, CRT getptd.
void* __cdecl rts_getptd() {
    const auto savedError = GetLastError();
    auto* thread = static_cast<std::uint32_t*>(TlsGetValue(rts_profile_tls_index_1002ce88));
    if (thread == nullptr) {
        thread = static_cast<std::uint32_t*>(rts_calloc(1, 116));
        if (thread != nullptr && TlsSetValue(rts_profile_tls_index_1002ce88, thread) != 0) {
            rts_initptd(thread);
            const auto id = GetCurrentThreadId();
            thread[1] = 0xffffffff;
            thread[0] = id;
        } else {
            rts_profile_crt_fatal_10017da5(16);
        }
    }
    SetLastError(savedError);
    return thread;
}

}

// === src/physics/rts_profile_find_character.cpp ===
namespace nr::physics {

// rts.dll 0x10016c70 and shared return tail 0x10016c60, CRT strchr.
char* __cdecl rts_strchr(const char* text, std::int32_t character) {
    const auto target = static_cast<unsigned char>(character);
    const char* cursor = text;
    while ((reinterpret_cast<std::uintptr_t>(cursor) & 3) != 0) {
        const auto value = static_cast<unsigned char>(*cursor);
        if (value == target) return const_cast<char*>(cursor);
        ++cursor;
        if (value == 0) return nullptr;
    }

    const std::uint32_t repeated = std::uint32_t(target) * 0x01010101;
    for (;;) {
        // The original aligned DWORD load can read past the terminator.
        const auto word = *reinterpret_cast<const std::uint32_t*>(cursor);
        const auto difference = word ^ repeated;
        const auto matchMask = (~difference ^ (difference + 0x7efefeff)) & 0x81010100;
        if (matchMask == 0) {
            const auto sum = word + 0x7efefeff;
            const auto zeroMask = (~word ^ sum) & 0x81010100;
            if (zeroMask != 0 &&
                ((zeroMask & 0x01010100) != 0 || (sum & 0x80000000) == 0)) {
                return nullptr;
            }
        } else {
            const auto bytes = *reinterpret_cast<const std::uint32_t*>(cursor);
            for (unsigned index = 0; index < 4; ++index) {
                const auto value = static_cast<unsigned char>(bytes >> (index * 8));
                if (value == target) return const_cast<char*>(cursor + index);
                if (value == 0) return nullptr;
            }
        }
        cursor += 4;
    }
}

}

// === src/physics/rts_profile_calloc.cpp ===
namespace nr::physics {

// rts.dll 0x1001f6de, CRT calloc, including both original cleanup paths.
void* __cdecl rts_calloc(std::uint32_t count, std::uint32_t size) {
    // The original multiply wraps to 32 bits without an overflow check.
    const auto requested = count * size;
    auto rounded = requested;
    if (rounded <= 0xffffffe0) {
        if (rounded == 0) rounded = 1;
        rounded = (rounded + 15) & 0xfffffff0;
    }

    do {
        void* allocation = nullptr;
        if (rounded <= 0xffffffe0) {
            const auto mode = rts_profile_heap_mode_1005924c;
            if (mode == 3) {
                if (requested <= rts_profile_small_heap_threshold_10059244) {
                    rts_profile_lock_1001a7ec(9);
                    {
    auto _nr_finally_0 = ::nr::make_scope_exit([&]() { rts_profile_unlock_1001a84d(9); }); allocation = rts_profile_small_heap_allocate_1001d1f8(requested); }
                    if (allocation != nullptr) rts_profile_fill_bytes_1001e930(allocation, 0, requested);
                }
            } else if (mode == 2 && rounded <= rts_profile_old_heap_threshold_1002ef44) {
                rts_profile_lock_1001a7ec(9);
                {
    auto _nr_finally_1 = ::nr::make_scope_exit([&]() { rts_profile_unlock_1001a84d(9); }); allocation = rts_profile_old_heap_allocate_1001e0bd(rounded >> 4); }
                if (allocation != nullptr) rts_profile_fill_bytes_1001e930(allocation, 0, rounded);
            }
            if (allocation != nullptr) return allocation;
            allocation = HeapAlloc(rts_profile_heap_handle_10059248, HEAP_ZERO_MEMORY, rounded);
        }
        if (allocation != nullptr) return allocation;
        if (rts_profile_new_handler_mode_10058d54 == 0) return nullptr;
    } while (rts_callnewh(rounded) != 0);
    return nullptr;
}

}

// === src/physics/rts_profile_initptd.cpp ===
namespace nr::physics {

// rts.dll 0x1001c05f, CRT initptd. These are the original two field writes.
void __cdecl rts_initptd(void* thread) {
    auto* bytes = static_cast<unsigned char*>(thread);
    *reinterpret_cast<std::uint32_t**>(bytes + 0x50) = rts_XcptActTab;
    *reinterpret_cast<std::uint32_t*>(bytes + 0x14) = 1;
}

}

// === src/physics/rts_profile_callnewh.cpp ===
namespace nr::physics {

// rts.dll 0x1001e61a, CRT callnewh.
std::int32_t __cdecl rts_callnewh(std::uint32_t size) {
    const auto handler = rts_pnhHeap;
    return handler != nullptr && handler(size) != 0 ? 1 : 0;
}

}

// === src/physics/rts_profile_heap_startup_data.cpp ===
namespace nr::physics {

const char rts_profile_heap_global_selection_10025690[23] = "__GLOBAL_HEAP_SELECTED";
const char rts_profile_heap_selection_name_100256a8[21] = "__MSVCRT_HEAP_SELECT";

}

// === src/physics/rts_profile_initialize_heap.cpp ===
namespace nr::physics {
// RTS 1001C732..1001C78E, 93 bytes. Publish each result before its native branch.
__declspec(noinline) std::int32_t __cdecl rts_profile_initialize_heap_1001c732(std::int32_t volatile flags_home) {
    const std::uint32_t flags = flags_home == 0;
    const HANDLE heap = HeapCreate(flags, 0x1000u, 0);
    *reinterpret_cast<HANDLE volatile*>(&rts_profile_heap_handle_10059248) = heap;
    if (!heap) return 0;
    const auto mode = rts_profile_select_heap_1001c5ea();
    *reinterpret_cast<volatile std::int32_t*>(&rts_profile_heap_mode_1005924c) = mode;
    std::uint32_t result;
    if (mode == 3) result = static_cast<std::uint32_t>(rts_profile_initialize_small_heap_1001ce5c(0x3F8u));
    else if (mode == 2) result = nr::physics::rts_ptr_to_u32(rts_profile_initialize_old_region_1001ddc5());
    else return 1;
    if (result) return 1;
    const HANDLE current = *reinterpret_cast<HANDLE volatile*>(&rts_profile_heap_handle_10059248);
    HeapDestroy(current);
    return 0;
}
}

// === src/physics/rts_profile_stack_probe.cpp ===
namespace nr::physics {

// rts.dll 0x10016bd0, 45 bytes (_chkstk / _alloca_probe). Portable placeholder.
void __cdecl rts_profile_stack_probe_10016bd0() {}

}

// === src/physics/rts_profile_uninitialize.cpp ===
namespace nr2003::core {
using namespace nr::physics;

// rts.dll 0x10012800, 8 bytes.
void __thiscall SeriesProfileValue::uninitialize_rts_10012800() {
    rts_unregister_profile_10010a20(this);
}

}

// === src/physics/rts_profile_destroy.cpp ===
namespace nr2003::core {
using namespace nr::physics;

// rts.dll 10012810. Restore the base table before unregistering the value.
void __thiscall SeriesProfileValue::destroy_rts_10012810() {
    auto* const base = const_cast<std::uint32_t*>(rts_profile_value_table_100251e8);
    static_cast<volatile SeriesProfileValue*>(this)->table = reinterpret_cast<void**>(base);
    rts_unregister_profile_10010a20(this);
}

}

// === src/physics/rts_profile_register.cpp ===
namespace nr::physics {
namespace {

struct ProfileFileEntry {
    const std::uint32_t* vtable;
    std::int32_t file_id;
    void* section_tree;
};

struct ProfileFileNode {
    std::uint32_t color;
    ProfileFileNode* parent;
    ProfileFileNode* left;
    ProfileFileNode* right;
    ProfileFileEntry* entry;
};

struct ProfileFileTree {
    std::uint32_t count;
    ProfileFileNode sentinel; // sentinel.left is the root (offset +0x0c)
};

void insert_file_node(ProfileFileTree* tree, ProfileFileNode* node, std::int32_t file_id) {
    ProfileFileNode* parent = &tree->sentinel;
    ProfileFileNode* current = tree->sentinel.left;
    bool insert_left = true;
    while (current != nullptr) {
        parent = current;
        if (file_id < current->entry->file_id) {
            current = current->left;
            insert_left = true;
        } else {
            current = current->right;
            insert_left = false;
        }
    }

    node->parent = parent;
    if (insert_left) {
        parent->left = node;
    } else {
        parent->right = node;
    }

    node->color = 1;
    while (node->parent != &tree->sentinel && node->parent->color == 1) {
        ProfileFileNode* p = node->parent;
        ProfileFileNode* gp = p->parent;
        if (p == gp->left) {
            ProfileFileNode* uncle = gp->right;
            if (uncle != nullptr && uncle->color == 1) {
                p->color = 0;
                uncle->color = 0;
                gp->color = 1;
                node = gp;
            } else {
                if (node == p->right) {
                    node = p;
                    reinterpret_cast<RtsProfileOpaque*>(node)->rotate_left_10011f20();
                }
                node->parent->color = 0;
                node->parent->parent->color = 1;
                reinterpret_cast<RtsProfileOpaque*>(node->parent->parent)->rotate_right_10011f60();
            }
        } else {
            ProfileFileNode* uncle = gp->left;
            if (uncle != nullptr && uncle->color == 1) {
                p->color = 0;
                uncle->color = 0;
                gp->color = 1;
                node = gp;
            } else {
                if (node == p->left) {
                    node = p;
                    reinterpret_cast<RtsProfileOpaque*>(node)->rotate_right_10011f60();
                }
                node->parent->color = 0;
                node->parent->parent->color = 1;
                reinterpret_cast<RtsProfileOpaque*>(node->parent->parent)->rotate_left_10011f20();
            }
        }
    }

    tree->sentinel.left->color = 0;
    ++tree->count;
}

}

// rts.dll 0x10010500, 944 bytes.
std::uint8_t __cdecl rts_register_profile_10010500(nr2003::core::SeriesProfileValue* profile) {
    if (rts_profiles_initialized_1004ce74 == 0 && rts_profiles_initializing_1004ce75 == 0) {
        return rts_defer_profile_10010960(profile);
    }
    if (profile == nullptr) {
        return 0;
    }

#ifndef _WIN32
    const std::int32_t file_id = profile->file_id_rts_10002ec0();
    const char* section_name = profile->section_name_rts_10002ed0();
    const char* value_name = profile->key_name_rts_10002ee0();
#else
    const auto* raw_profile = reinterpret_cast<const std::uint8_t*>(profile);
    const std::int32_t file_id = *reinterpret_cast<const std::int32_t*>(raw_profile + 0x04);
    const char* section_name = *reinterpret_cast<const char* const*>(raw_profile + 0x08);
    const char* value_name = *reinterpret_cast<const char* const*>(raw_profile + 0x0c);
#endif

    if (rts_valid_profile_name_100108b0(section_name) == 0 ||
        rts_valid_profile_name_100108b0(value_name) == 0) {
        return 0;
    }

    void* file_sections = rts_cached_profile_file_1004ce78;
    if (file_sections == nullptr || rts_cached_profile_id_1004ce7c != file_id) {
        file_sections = rts_find_profile_file_100110f0(file_id);
        if (file_sections == nullptr) {
            void* entry_mem = nullptr;
            ProfileFileEntry* file_entry = nullptr;
            if (rts_memory_allocate_1000c530(&entry_mem, 0x0c) != 0 && entry_mem != nullptr) {
                file_entry = static_cast<ProfileFileEntry*>(entry_mem);
                file_entry->vtable = rts_profile_file_table_10025420;
                file_entry->file_id = file_id;
                file_entry->section_tree = nullptr;
            }

            void* sec_tree_mem = nullptr;
            void* sec_tree = nullptr;
            if (rts_memory_allocate_1000c530(&sec_tree_mem, 0x14) != 0 && sec_tree_mem != nullptr) {
                sec_tree = sec_tree_mem;
                *static_cast<std::uint32_t*>(sec_tree) = 0;
                auto* sentinel = static_cast<std::uint8_t*>(sec_tree) + 4;
                reinterpret_cast<RtsProfileOpaque*>(sentinel)->construct_tree_100027f0();
                *reinterpret_cast<void**>(static_cast<std::uint8_t*>(sec_tree) + 8) = sentinel;
            }

            file_entry->section_tree = sec_tree;

            auto* global_tree = static_cast<ProfileFileTree*>(rts_profile_file_tree_10010350());
            auto* node_pool = static_cast<std::uint8_t*>(rts_profile_node_pool_10012700());
            void* raw_node = reinterpret_cast<RtsProfileOpaque*>(node_pool + 0x14)->allocate_node_100027c0(
                0x14, 1, rts_profile_node_name_1002b190);
            void* file_entry_ptr = file_entry;
            auto* node = (raw_node != nullptr)
                ? static_cast<ProfileFileNode*>(
                      reinterpret_cast<RtsProfileOpaque*>(raw_node)->construct_node_10012680(&file_entry_ptr))
                : nullptr;
            if (node != nullptr) {
                insert_file_node(global_tree, node, file_entry->file_id);
            } else {
                void* dummy = nullptr;
                reinterpret_cast<RtsProfileOpaque*>(global_tree)->tree_end_100124c0(&dummy);
            }

            file_sections = file_entry->section_tree;
        }
    }

    bool section_cached = false;
    if (rts_cached_profile_file_1004ce78 != nullptr &&
        rts_cached_profile_id_1004ce7c == file_id &&
        rts_cached_profile_section_1004ce80 != nullptr) {
        if (rts_cached_profile_section_name_1004ce84 == nullptr) {
            section_cached = (section_name == nullptr);
        } else {
            section_cached = (rts_compare_profile_names_100180e0(
                rts_cached_profile_section_name_1004ce84, section_name) == 0);
        }
    }

    void* value_tree = nullptr;
    if (section_cached) {
        value_tree = rts_cached_profile_section_1004ce80;
    } else {
        value_tree = rts_find_profile_section_10011180(file_sections, section_name);
        if (value_tree == nullptr) {
            void* sec_mem = rts_profile_allocate_1000ab10(
                0x0c, rts_profile_manager_name_1002ba60, rts_profile_source_name_1002ba2c);
            void* sec_entry = (sec_mem != nullptr)
                ? reinterpret_cast<RtsProfileOpaque*>(sec_mem)->construct_section_10011fa0(section_name)
                : nullptr;

            void* vt_mem = nullptr;
            void* vt = (rts_memory_allocate_1000c530(&vt_mem, 0x14) != 0 && vt_mem != nullptr)
                ? reinterpret_cast<RtsProfileOpaque*>(vt_mem)->construct_section_tree_10011fc0()
                : nullptr;
            *reinterpret_cast<void**>(static_cast<std::uint8_t*>(sec_entry) + 8) = vt;

            void* inserted_sec = nullptr;
            reinterpret_cast<RtsProfileOpaque*>(file_sections)->insert_section_10012260(
                &inserted_sec, &sec_entry);
            value_tree = *reinterpret_cast<void**>(static_cast<std::uint8_t*>(sec_entry) + 8);
        }
    }

    rts_cached_profile_file_1004ce78 = file_sections;
    rts_cached_profile_id_1004ce7c = file_id;
    rts_cached_profile_section_1004ce80 = value_tree;
    rts_cached_profile_section_name_1004ce84 = section_name;

    void* val_entry = rts_profile_allocate_1000ab10(
        0x08, rts_profile_manager_name_1002baa4, rts_profile_source_name_1002ba70);
    if (val_entry != nullptr) {
        *reinterpret_cast<nr2003::core::SeriesProfileValue**>(val_entry) = profile;
        *reinterpret_cast<const char**>(static_cast<std::uint8_t*>(val_entry) + 4) = value_name;
    }

    void* inserted_val = nullptr;
    reinterpret_cast<RtsProfileOpaque*>(value_tree)->insert_value_10012010(&inserted_val, &val_entry);
    return 1;
}

}

// === src/physics/rts_profile_name.cpp ===
namespace nr::physics {
// RTS 100108B0: the original name home becomes the live signed loop bound.
std::uint8_t __cdecl rts_valid_profile_name_100108b0(const char* name_arg) {
#ifndef _WIN32
    if (name_arg == nullptr || name_arg[0] == '\0')
        return 0;
    const std::size_t length = std::strlen(name_arg);
    if (rts_profile_isspace_10016a3f(static_cast<std::int8_t>(name_arg[0])) != 0)
        return 0;
    if (rts_profile_isspace_10016a3f(static_cast<std::int8_t>(name_arg[length - 1u])) != 0)
        return 0;
    for (std::size_t i = 0; i < length; ++i) {
        const auto character = static_cast<std::uint8_t>(name_arg[i]);
        const auto signed_character = static_cast<std::int8_t>(character);
        if (rts_profile_ispunct_10016a67(signed_character) != 0 && character != '_')
            return 0;
        if (rts_profile_iscntrl_10016b19(signed_character) != 0)
            return 0;
        if (rts_profile_isprint_10016abd(signed_character) == 0)
            return 0;
        if (character == ';')
            return 0;
    }
    return 1;
#else
    (void)name_arg;
    auto* const homes = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    const auto name = homes[0];
    if (name == 0)
        return 0;
    const auto first = *reinterpret_cast<const volatile std::uint8_t*>(name);
    if (first == 0)
        return 0;
    auto cursor = name;
    auto remaining = 0xffffffffu;
    do {
        const auto character = *reinterpret_cast<const volatile std::uint8_t*>(cursor);
        ++cursor;
        --remaining;
        if (character == 0)
            break;
    } while (remaining != 0);
    const auto length = 0xffffffffu - remaining - 1u;
    homes[0] = length;
    if (rts_profile_isspace_10016a3f(static_cast<std::int8_t>(first)) != 0)
        return 0;
    const auto last = *reinterpret_cast<const volatile std::uint8_t*>(name + length - 1u);
    if (rts_profile_isspace_10016a3f(static_cast<std::int8_t>(last)) != 0)
        return 0;
    if (static_cast<std::int32_t>(length) <= 0)
        return 1;
    std::uint32_t offset = 0;
    do {
        const auto character = *reinterpret_cast<const volatile std::uint8_t*>(name + offset);
        const auto signed_character = static_cast<std::int8_t>(character);
        if (rts_profile_ispunct_10016a67(signed_character) != 0 && character != '_')
            return 0;
        if (rts_profile_iscntrl_10016b19(signed_character) != 0)
            return 0;
        if (rts_profile_isprint_10016abd(signed_character) == 0)
            return 0;
        if (character == ';')
            return 0;
        const auto bound = homes[0];
        ++offset;
        if (static_cast<std::int32_t>(offset) >= static_cast<std::int32_t>(bound))
            return 1;
    } while (true);
#endif
}
}

// === src/physics/rts_profile_defer.cpp ===
namespace nr::physics {
// RTS 10010960: the original public profile word becomes the saved head anchor.
std::uint8_t __cdecl rts_defer_profile_10010960(nr2003::core::SeriesProfileValue* profile_ptr) {
#ifndef _WIN32
    if (profile_ptr == nullptr)
        return 0;
    const char* section = profile_ptr->section_name_rts_10002ed0();
    const char* name = profile_ptr->key_name_rts_10002ee0();
    if (rts_valid_profile_name_100108b0(section) == 0)
        return 0;
    if (rts_valid_profile_name_100108b0(name) == 0)
        return 0;
    auto** anchor = rts_profile_deferred_head_10010340();
    auto* node = *anchor;
    nr2003::core::SeriesProfileValue* previous = nullptr;
    const std::int32_t profile_id = profile_ptr->file_id_rts_10002ec0();
    while (node != nullptr) {
        const std::uint32_t difference =
            static_cast<std::uint32_t>(node->file_id_rts_10002ec0()) -
            static_cast<std::uint32_t>(profile_id);
        bool before = (difference & 0x80000000u) != 0;
        if (!before) {
            if (difference != 0)
                break;
            auto order = rts_compare_profile_names_100180e0(node->section_name_rts_10002ed0(), section);
            before = order < 0;
            if (!before) {
                if (order > 0)
                    break;
                order = rts_compare_profile_names_100180e0(node->key_name_rts_10002ee0(), name);
                before = order < 0;
                if (order > 0)
                    break;
            }
        }
        if (before)
            previous = node;
        node = node->next_value_rts_10002f40();
    }
    const auto set_next = [](nr2003::core::SeriesProfileValue* obj, nr2003::core::SeriesProfileValue* next) {
        const std::uint32_t tok = nr::physics::rts_ptr_to_u32(next);
        std::memcpy(reinterpret_cast<std::uint8_t*>(obj) + 30u, &tok, sizeof(tok));
    };
    if (previous == nullptr) {
        set_next(profile_ptr, *anchor);
        *anchor = profile_ptr;
    } else {
        auto* next = previous->next_value_rts_10002f40();
        set_next(previous, profile_ptr);
        set_next(profile_ptr, next);
    }
    return 1;
#else
    using persistent_detail::Word;
    const auto profile = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(profile_ptr));
    if (profile == 0)
        return 0;
    const auto section = reinterpret_cast<const Word*>(profile + 8u)->value;
    const auto name = reinterpret_cast<const Word*>(profile + 12u)->value;
    if (rts_valid_profile_name_100108b0(reinterpret_cast<const char*>(section)) == 0)
        return 0;
    if (rts_valid_profile_name_100108b0(reinterpret_cast<const char*>(name)) == 0)
        return 0;
    const auto anchor = reinterpret_cast<std::uintptr_t>(rts_profile_deferred_head_10010340());
    auto node = reinterpret_cast<const Word*>(anchor)->value;
    std::uint32_t previous = 0;
    if (node != 0) {
        do {
            const auto node_id = reinterpret_cast<const Word*>(node + 4u)->value;
            const auto profile_id = reinterpret_cast<const Word*>(profile + 4u)->value;
            const auto difference = node_id - profile_id;
            bool before = (difference & 0x80000000u) != 0;
            if (!before) {
                if (difference != 0)
                    break;
                const auto current_section = reinterpret_cast<const Word*>(node + 8u)->value;
                auto order = rts_compare_profile_names_100180e0(
                    reinterpret_cast<const char*>(current_section), reinterpret_cast<const char*>(section));
                before = order < 0;
                if (!before) {
                    if (order > 0)
                        break;
                    const auto current_name = reinterpret_cast<const Word*>(profile + 12u)->value;
                    const auto node_name = reinterpret_cast<const Word*>(node + 12u)->value;
                    order = rts_compare_profile_names_100180e0(
                        reinterpret_cast<const char*>(node_name), reinterpret_cast<const char*>(current_name));
                    before = order < 0;
                    if (order > 0)
                        break;
                }
            }
            if (before)
                previous = node;
            node = reinterpret_cast<const Word*>(node + 30u)->value;
        } while (node != 0);
    }
    if (previous == 0) {
        const auto next = reinterpret_cast<const Word*>(anchor)->value;
        reinterpret_cast<Word*>(profile + 30u)->value = next;
        reinterpret_cast<Word*>(anchor)->value = profile;
    } else {
        const auto next = reinterpret_cast<const Word*>(previous + 30u)->value;
        reinterpret_cast<Word*>(previous + 30u)->value = profile;
        reinterpret_cast<Word*>(profile + 30u)->value = next;
    }
    return 1;
#endif
}
}

// === src/physics/rts_profile_deferred_head.cpp ===
NR_ASSERT_LAYOUT_32((sizeof(void*) == 4), "");

#pragma runtime_checks("", off)
#pragma optimize("gty", on)
namespace nr::physics {

// rts.dll 10010340..10010345 returns the state address, not its contents.
nr2003::core::SeriesProfileValue** __cdecl rts_profile_deferred_head_10010340() {
    return &rts_deferred_profile_head_1004ce70;
}

}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/physics/rts_profile_malloc.cpp ===
namespace nr::physics {

// RTS 100191BE..100191CF, 18 bytes. Capture the mode before the original size word.
__declspec(noinline) void* __cdecl rts_profile_crt_malloc_100191be(std::uint32_t size_arg) {
    const auto mode = *reinterpret_cast<const volatile std::int32_t*>(&rts_profile_new_handler_mode_10058d54);
#ifndef _WIN32
    return rts_profile_allocate_retry_100191d0(size_arg, mode);
#else
    (void)size_arg;
    const auto size = *(static_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1);
    return rts_profile_allocate_retry_100191d0(size, mode);
#endif
}

}

// === src/physics/rts_profile_allocate_retry.cpp ===
namespace nr::physics {

// RTS 100191D0..100191FB, 44 bytes. The size guard runs only before the first attempt.
__declspec(noinline) void* __cdecl rts_profile_allocate_retry_100191d0(std::uint32_t size_arg, std::int32_t mode_arg) {
#ifndef _WIN32
    if (size_arg > 0xffffffe0u) return nullptr;
    for (;;) {
        void* const result = rts_profile_allocate_heap_100191fc(size_arg);
        if (result != nullptr) return result;
        if (mode_arg == 0) return nullptr;
        if (rts_callnewh(size_arg) == 0) return nullptr;
    }
#else
    (void)size_arg; (void)mode_arg;
    const auto* homes = static_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    if (homes[0] > 0xffffffe0u) return nullptr;
    for (;;) {
        void* const result = rts_profile_allocate_heap_100191fc(homes[0]);
        if (result != nullptr) return result;
        if (homes[1] == 0) return nullptr;
        const auto pending = homes[0];
        if (rts_callnewh(pending) == 0) return nullptr;
    }
#endif
}

}
