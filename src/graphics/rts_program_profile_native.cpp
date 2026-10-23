#include "rts_program_profile_native.h"
#include "network/rts_options_profile.h"
#include "network/rts_message_format.h"
#include "network/rts_product_startup.h"
#include "physics/rts_profile.h"
#include "physics/rts_profile_command_line.h"
#include "physics/rts_profile_heap_startup.h"
#include "physics/rts_profile_native_error.h"

namespace nr2003::network {
namespace {
template<class T> volatile T& field(std::uint8_t* object, std::uint32_t offset) {
    return *reinterpret_cast<volatile T*>(object + offset);
}
struct Link {
    std::uint8_t* volatile entry;
    Link* volatile next;
};
static_assert(sizeof(Link) == 8);

std::uint32_t length(const char* text) {
    const volatile char* cursor = text;
    std::uint32_t remaining = 0xFFFFFFFFu;
    while (remaining != 0) {
        --remaining;
        if (*cursor++ == 0) break;
    }
    return ~remaining - 1;
}
}

// rts.dll 1000D880..1000D89F. Only these five fields are initialized.
__declspec(noinline) std::uint8_t* __fastcall rts_program_profile_construct_1000d880(std::uint8_t* object, void*) {
    field<Link*>(object, 0x109) = nullptr;
    field<Link*>(object, 0x105) = nullptr;
    field<const std::uint32_t*>(object, 0) = rts_program_profile_table_100253b0;
    field<std::uint8_t>(object, 4) = 0;
    field<std::uint8_t>(object, 0x10D) = 0;
    return object;
}

// rts.dll 1000D8A0..1000D8D5. Capture the filename before the receiver stores.
__declspec(noinline) std::uint8_t* __fastcall rts_program_profile_open_1000d8a0(std::uint8_t* object, void*, const char* filename) {
    std::uint8_t* volatile owner = object;
    const char* volatile source = static_cast<const char* volatile&>(filename);
    field<Link*>(owner, 0x109) = nullptr;
    field<Link*>(owner, 0x105) = nullptr;
    field<const std::uint32_t*>(owner, 0) = rts_program_profile_table_100253b0;
    field<std::uint8_t>(owner, 4) = 0;
    field<std::uint8_t>(owner, 0x10D) = 0;
    if (source != nullptr) rts_runtime_load_options_1000d930(owner, nullptr, source);
    return owner;
}

// RTS 1000D8E0, 75 bytes. Keep native free packets and callback-driven reads.
#pragma runtime_checks("", off)
__declspec(naked) void __fastcall rts_program_profile_destroy_1000d8e0(std::uint8_t* object, void*) {
    __asm {
    native_1000d8e0:
        push	ebx
    native_1000d8e1:
        push	edi
    native_1000d8e2:
        mov	edi, ecx
    native_1000d8e4:
        mov	dword ptr [edi], offset rts_program_profile_table_100253b0
    native_1000d8ea:
        call	rts_runtime_release_options_1000df30
    native_1000d8ef:
        xor	ebx, ebx
    native_1000d8f1:
        mov	byte ptr [edi + 4h], bl
    native_1000d8f4:
        mov	eax, dword ptr [edi + 105h]
    native_1000d8fa:
        cmp	eax, ebx
    native_1000d8fc:
        je	native_1000d91c
    native_1000d8fe:
        push	esi
    native_1000d8ff:
        mov	esi, dword ptr [eax + 4h]
    native_1000d902:
        cmp	eax, ebx
    native_1000d904:
        je	native_1000d90f
    native_1000d906:
        push	eax
    native_1000d907:
        call	nr::physics::rts_memory_free_1000c5b0
    native_1000d90c:
        add	esp, 4h
    native_1000d90f:
        cmp	esi, ebx
    native_1000d911:
        mov	eax, esi
    native_1000d913:
        jne	native_1000d8ff
    native_1000d915:
        mov	dword ptr [edi + 105h], ebx
    native_1000d91b:
        pop	esi
    native_1000d91c:
        mov	dword ptr [edi + 109h], ebx
    native_1000d922:
        mov	dword ptr [edi + 105h], ebx
    native_1000d928:
        pop	edi
    native_1000d929:
        pop	ebx
    native_1000d92a:
        ret
    }
}
#pragma runtime_checks("", restore)

// rts.dll 1000FD30..1000FD51. Read the public deletion word after destruction.
__declspec(noinline) std::uint8_t* __fastcall rts_program_profile_delete_1000fd30(std::uint8_t* object, void*, std::uint32_t flags) {
    std::uint8_t* volatile owner = object;
    rts_program_profile_destroy_1000d8e0(owner, nullptr);
    if ((static_cast<volatile std::uint32_t&>(flags) & 1) != 0 && owner != nullptr)
        nr::physics::rts_memory_free_1000c5b0(owner);
    return owner;
}

// rts.dll 1000E000..1000E08B. Comparisons can replace the shared iteration cursor.
__declspec(noinline) std::uint8_t* __fastcall rts_program_profile_find_section_1000e000(std::uint8_t* object, void*, const char* section) {
    std::uint8_t* volatile owner = object;
    char text[100];
    rts_format_buffer_100166e0(text, rts_program_profile_section_format_1002ba00,
        static_cast<const char* volatile&>(section));
    const auto size = length(text);
    auto* node = field<Link*>(owner, 0x105);
    while (node != nullptr) {
        std::uint8_t* volatile entry = node->entry;
        auto* next = node->next;
        field<Link*>(owner, 0x109) = next;
        if (entry == nullptr) return entry;
        if (nr::physics::rts_profile_compare_prefix_10018240(reinterpret_cast<char*>(entry), text, size) == 0)
            return entry;
        node = field<Link*>(owner, 0x109);
    }
    return nullptr;
}

// rts.dll 1000E090..1000E166. Keep the native two-pass section repositioning.
__declspec(noinline) std::uint8_t* __fastcall rts_program_profile_find_entry_1000e090(std::uint8_t* object, void*, const char* section, const char* key) {
    std::uint8_t* volatile owner = object;
    const char* volatile name = static_cast<const char* volatile&>(key);
    const auto size = length(name);
    auto* section_entry = rts_program_profile_find_section_1000e000(owner, nullptr,
        static_cast<const char* volatile&>(section));
    if (section_entry == nullptr) return nullptr;
    auto* head = field<Link*>(owner, 0x105);
    auto* node = head;
    while (node != nullptr && node->entry != section_entry) node = node->next;
    if (node != nullptr) {
        field<Link*>(owner, 0x109) = head;
        while (head != nullptr) {
            auto* cursor = field<Link*>(owner, 0x109);
            if (cursor->entry == section_entry) break;
            head = cursor->next;
            field<Link*>(owner, 0x109) = head;
        }
    }
    node = field<Link*>(owner, 0x109);
    if (node != nullptr) field<Link*>(owner, 0x109) = node->next;
    node = field<Link*>(owner, 0x109);
    while (node != nullptr) {
        std::uint8_t* volatile entry = node->entry;
        auto* next = node->next;
        field<Link*>(owner, 0x109) = next;
        if (entry == nullptr || field<std::uint8_t>(entry, 0) == '[') return nullptr;
        if (nr::physics::rts_profile_compare_prefix_10018240(reinterpret_cast<char*>(entry), name, size) == 0 &&
            field<std::uint8_t>(entry, size) == '=') return entry;
        node = field<Link*>(owner, 0x109);
    }
    return nullptr;
}

// Preserve public argument homes instead of optimized buffer-security shadow copies.
#pragma optimize("", off)
// rts.dll 1000DCB0..1000DD7C. Output/capacity are captured before the first provider call.
__declspec(noinline) std::uint32_t __fastcall rts_program_profile_get_text_1000dcb0(std::uint8_t* object, void*, const char* section, const char* key, char* output, const char* fallback, std::uint32_t capacity) {
    std::uint8_t* volatile owner = object;
    char* volatile destination = static_cast<char* volatile&>(output);
    const auto size = static_cast<volatile std::uint32_t&>(capacity);
    const auto count = size - 1;
    nr::physics::rts_strncpy(destination, static_cast<const char* volatile&>(fallback), count);
    *reinterpret_cast<volatile char*>(reinterpret_cast<std::uintptr_t>(destination) + count) = 0;
    auto* entry = rts_program_profile_find_entry_1000e090(owner, nullptr,
        static_cast<const char* volatile&>(section), static_cast<const char* volatile&>(key));
    if (entry == nullptr) return 0;
    char text[100];
    auto* input = reinterpret_cast<const volatile char*>(entry);
    auto* cursor = reinterpret_cast<volatile char*>(text);
    char character;
    do { character = *input++; *cursor++ = character; } while (character != 0);
    auto* separator = nr::physics::rts_strchr(text, ';');
    if (separator != nullptr) *reinterpret_cast<volatile char*>(separator) = 0;
    separator = nr::physics::rts_strchr(text, '=');
    if (separator == nullptr) return 0;
    ++separator;
    if (length(separator) != 0) {
        nr::physics::rts_strncpy(destination, separator, count);
        *reinterpret_cast<volatile char*>(reinterpret_cast<std::uintptr_t>(destination) + count) = 0;
    } else {
        *reinterpret_cast<volatile char*>(destination) = 0;
    }
    return 1;
}

// rts.dll 1000DD80..1000DDDD. Convert even when text lookup reports failure.
__declspec(noinline) std::uint32_t __fastcall rts_program_profile_get_integer_1000dd80(std::uint8_t* object, void*, const char* section, const char* key, std::int32_t* output, std::int32_t fallback) {
    std::uint8_t* volatile owner = object;
    struct { char fallback[20]; char value[20]; } text;
    rts_format_buffer_100166e0(text.fallback, rts_program_profile_number_format_1002b9f8,
        static_cast<volatile std::int32_t&>(fallback));
    const auto result = rts_program_profile_get_text_1000dcb0(owner, nullptr,
        static_cast<const char* volatile&>(section), static_cast<const char* volatile&>(key), text.value, text.fallback, 20);
    std::int32_t* volatile destination = static_cast<std::int32_t* volatile&>(output);
    if (destination != nullptr) {
        const auto value = product_atoi_10016db7(text.value);
        *reinterpret_cast<volatile std::int32_t*>(destination) = value;
    }
    return result;
}
#pragma optimize("", on)

}
