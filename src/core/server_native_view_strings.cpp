#include "../platform/ptr32.h"
#include "server_native_view_strings.h"

#include "crt_memory.h"
#include "menus/audio_object_allocate.h"
#include "runtime/rts_startup.h"

#include <cstring>
#include <intrin.h>
#include <stdexcept>

#pragma intrinsic(_AddressOfReturnAddress)

namespace nr2003::server {

// Server 00401D10 uses its incoming size slot as the RTS output cell.
__declspec(noinline) void* __cdecl allocate_no_track_object_00401d10(std::uint32_t size) {
#ifndef _WIN32
    void* allocation = nullptr;
    const auto status = ::_memAlloc(&allocation, size);
    return status != 0 ? allocation : nullptr;
#else
    auto* const home = reinterpret_cast<void**>(static_cast<char*>(_AddressOfReturnAddress()) + 4);
    const auto status = ::_memAlloc(home, size);
    auto* const allocation = *static_cast<void* volatile*>(home);
    return status != 0 ? allocation : nullptr;
#endif
}

namespace view_text {
namespace {

constexpr std::uint32_t max_length = 0xfffffffdu;
// Server 006FB5F8 is the empty data byte; the preceding byte is 0xff.
const char empty_text[]{'\xff', '\0'};

volatile std::uint8_t& reference_byte(const char* data) {
    return *reinterpret_cast<volatile std::uint8_t*>(reinterpret_cast<std::uintptr_t>(data) - 1u);
}

unsigned allocation_bytes(std::uint32_t capacity) {
    const auto size = capacity + 2u;
    return (size & 0x80000000u) != 0 ? 0u : size;
}

void copy_bytes(char* destination, const char* source, std::uint32_t count) {
    if (count != 0) std::memcpy(destination, source, count);
}

void assign_span(Text& destination, const Text& source, std::uint32_t position,
                 std::uint32_t count, std::uint32_t source_length, bool substring) {
    if (count != 0 && count == source_length) {
        // The native reference test zero-extends the byte before comparing to
        // signed -1, so every byte value takes the shared-buffer path.
        (void)reference_byte(characters(source));
        destroy(destination);
        auto* const data = const_cast<char*>(characters(source));
        destination.data = data;
        destination.length = source.length;
        destination.capacity = source.capacity;
        auto& references = reference_byte(data);
        references = static_cast<std::uint8_t>(references + 1u);
    } else if (reserve_view_text_00630a40(&destination, nullptr, count, true)) {
        const auto* const first = characters(source) + position;
        copy_bytes(destination.data, first, count);
        // 00640317 reloads data before length is written; 00630A20 does the reverse.
        if (!substring) destination.length = count;
        auto* const data = destination.data;
        if (substring) destination.length = count;
        static_cast<volatile char*>(data)[count] = '\0';
    }
}

} // namespace

// 006330E0. Only an exception from the first allocation retries at the
// unrounded size. A null return is not an exception or a recoverable result.
void grow(Text& text, std::uint32_t requested) {
    std::uint32_t capacity = requested | 0x1fu;
    if (capacity > max_length) capacity = requested;
    void* allocation;
    try {
        allocation = allocate_no_track_object_00401d10(allocation_bytes(capacity));
    } catch (...) {
        capacity = requested;
        allocation = allocate_no_track_object_00401d10(allocation_bytes(capacity));
    }
    const auto length = text.length;
    auto* const data = reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(allocation) + 1u);
    if (length != 0) copy_bytes(data, text.data, length);
    release_data(text.data);
    text.capacity = capacity;
    text.data = data;
    reference_byte(data) = 0;
    *reinterpret_cast<volatile char*>(data + length) = '\0';
}

namespace {

template <class T>
struct [[gnu::packed, gnu::may_alias]] WideField {
    T value;
};

template <class T = std::uint32_t>
volatile WideField<T>& wide_field(std::uintptr_t base, std::uint32_t offset = 0) {
    return *reinterpret_cast<volatile WideField<T>*>(base + offset);
}

void release_wide_data(std::uint32_t data) {
    if (data == 0) return;
#ifndef _WIN32
    auto* const ptr = nr::platform::u32_to_ptr<std::uint8_t>(data);
    const auto references = ptr[-1];
    if (references != 0)
        ptr[-1] = static_cast<std::uint8_t>(references - 1u);
    else
        ::_memFree(ptr - 2u);
#else
    auto& header = wide_field<std::uint8_t>(data - 1u);
    const auto references = header.value;
    if (references != 0)
        header.value = static_cast<std::uint8_t>(references - 1u);
    else if (data != 2u)
        ::_memFree(reinterpret_cast<void*>(data - 2u));
#endif
}

std::uint32_t wide_allocation_bytes(std::uint32_t capacity) {
    return allocation_bytes(capacity) * 2u;
}

} // namespace

// Server 0062E330 reads just the low byte of the incoming flag.
__declspec(noinline) void __fastcall reset_wide_0062e330(void* receiver, void*, std::uint32_t flag_arg) {
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
#ifndef _WIN32
    if ((flag_arg & 0xffu) != 0) release_wide_data(wide_field(self, 4).value);
#else
    (void)flag_arg;
    const auto* const flag = static_cast<const volatile std::uint8_t*>(
        _AddressOfReturnAddress()) + sizeof(void*);
    if (*flag != 0) release_wide_data(wide_field(self, 4).value);
#endif
    wide_field(self, 4).value = 0;
    wide_field(self, 8).value = 0;
    wide_field(self, 0xc).value = 0;
}

// Server 00633AA0. The first allocation and its publication are both in
// state 0. The retry consumes the current incoming home, not a saved length.
__declspec(noinline) std::uint32_t __fastcall grow_wide_00633aa0(
    void* receiver, void*, std::uint32_t requested_arg) {
#ifndef _WIN32
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto requested = requested_arg;
    std::uint32_t capacity = requested | 0x1fu;
    if (capacity > 0x7ffffffdu) capacity = requested;
    auto* allocation = static_cast<std::uint8_t*>(
        allocate_no_track_object_00401d10(wide_allocation_bytes(capacity)));
    auto* const data_ptr = allocation + 2u;
    const auto length = wide_field(self, 8).value;
    const auto old_token = wide_field(self, 4).value;
    if (length != 0 && old_token != 0) {
        auto* const old_ptr = nr::platform::u32_to_ptr<std::uint8_t>(old_token);
        std::memcpy(data_ptr, old_ptr, static_cast<std::size_t>(length) * 2u);
    }
    release_wide_data(old_token);
    const auto data_token = nr::platform::ptr_to_u32(data_ptr);
    wide_field(self, 0xc).value = capacity;
    wide_field(self, 4).value = data_token;
    data_ptr[-1] = 0;
    *reinterpret_cast<std::uint16_t*>(data_ptr + static_cast<std::size_t>(length) * 2u) = 0;
    return data_token;
#else
    (void)requested_arg;
    auto* const home = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    const auto self = reinterpret_cast<std::uintptr_t>(receiver);
    const auto requested = *home;
    volatile std::uint32_t capacity = requested | 0x1fu;
    if (capacity > 0x7ffffffdu) capacity = requested;

    auto publish = [&]() -> std::uint32_t {
        const auto length = wide_field(self, 8).value;
        if (length != 0) {
            auto destination = *home + 2u;
            auto source = wide_field(self, 4).value;
            for (auto remaining = length; remaining != 0; --remaining) {
                const auto unit = wide_field<std::uint16_t>(source).value;
                wide_field<std::uint16_t>(destination).value = unit;
                source += 2u;
                destination += 2u;
            }
        }
        release_wide_data(wide_field(self, 4).value);
        const auto data = *home + 2u;
        wide_field(self, 0xc).value = capacity;
        wide_field(self, 4).value = data;
        wide_field<std::uint8_t>(data - 1u).value = 0;
        wide_field<std::uint16_t>(data + 2u * length).value = 0;
        return data;
    };

    try {
        *home = nr::platform::ptr_to_u32(
            allocate_no_track_object_00401d10(wide_allocation_bytes(capacity)));
        return publish();
    } catch (...) {
        capacity = *home;
        *home = nr::platform::ptr_to_u32(
            allocate_no_track_object_00401d10(wide_allocation_bytes(capacity)));
        return publish();
    }
#endif
}

const char* characters(const Text& text) {
    const auto* const data = text.data;
    return data != nullptr ? data : empty_text + 1;
}

void release_data(char* data) {
    if (data == nullptr) return;
    auto& references = reference_byte(data);
    const auto count = references;
    if (count != 0) references = static_cast<std::uint8_t>(count - 1u);
    else ::_memFree(data - 1);
}

// 0062CF80 (unwind) and 0062DD60 with release=true.
void destroy(Text& text) {
    release_data(text.data);
    text.data = nullptr;
    text.length = 0;
    text.capacity = 0;
}

// 00640190, with a fresh output distinct from the input at both parser sites.
void construct_substring(Text& output, const Text& source, std::uint32_t position, std::uint32_t count) {
    output.tag = static_cast<std::uint8_t>(position);
    output.data = nullptr;
    output.length = 0;
    output.capacity = 0;
    if (position > source.length) throw std::out_of_range("invalid string position");
    const auto length = source.length;
    const auto remaining = length - position;
    assign_span(output, source, position, count < remaining ? count : remaining, length, true);
}

void assign_distinct(Text& destination, const Text& source) {
    const auto length = source.length;
    assign_span(destination, source, 0, length, length, false);
}

// 00638660's unnamed-host branch erases the retained name without freeing
// unique storage. A shared name is detached before moving the tail.
void erase_all(Text& text) {
    const auto length = text.length;
    if (length == 0) return;
    const auto* const original = text.data;
    if (original != nullptr && reference_byte(original) != 0)
        reserve_view_text_00630a40(&text, nullptr, length, false);
    auto* const writable = text.data;
    if (writable != nullptr) reference_byte(writable) = 0;
    auto* const data = text.data;
    const auto before = text.length;
    core::crt_move_006c5390(data, data + length, before - length); // Server 006C4EA0.
    const auto remaining = text.length - length;
    if (reserve_view_text_00630a40(&text, nullptr, remaining, false)) {
        auto* const output = text.data;
        text.length = remaining;
        static_cast<volatile char*>(output)[remaining] = '\0';
    }
}

} // namespace view_text

// Server 00630A40: return AL, with receiver in ECX and two stack arguments.
bool __fastcall reserve_view_text_00630a40(void* receiver, void*, std::uint32_t requested, bool discard) {
    using namespace view_text;
    auto& text = *static_cast<Text*>(receiver);
    if (requested > max_length) throw std::length_error("string too long");
    if (discard) text.length = 0;
    else if (requested < text.length) text.length = requested;

    auto* const data = text.data;
    if (data != nullptr) {
        auto& references = reference_byte(data);
        const auto count = references;
        if (count != 0) {
            if (requested == 0) {
                text.data = nullptr;
                text.length = 0;
                text.capacity = 0;
                references = static_cast<std::uint8_t>(count - 1u);
                return false;
            }
            grow(text, requested);
            return true;
        }
    }

    if (requested == 0) {
        if (discard) {
            if (data != nullptr) {
                auto& references = reference_byte(data);
                const auto count = references;
                if (count != 0) {
                    text.data = nullptr;
                    text.capacity = 0;
                    text.length = 0;
                    references = static_cast<std::uint8_t>(count - 1u);
                    return false;
                }
                ::_memFree(data - 1);
            }
            text.data = nullptr;
            text.capacity = 0;
            text.length = 0;
        } else if (data != nullptr) {
            *static_cast<volatile char*>(data) = '\0';
            text.length = 0;
        }
        return false;
    }

    const auto capacity = text.capacity;
    if (discard) {
        if (capacity > 0x1fu || capacity < requested) {
            release_data(data);
            text.data = nullptr;
            text.length = 0;
            text.capacity = 0;
            grow(text, requested);
        }
    } else if (capacity < requested) {
        grow(text, requested);
    }
    return true;
}

} // namespace nr2003::server
