#include "rts_archive_file.h"
#include "../menus/rts_streaming_source.h"
#include "rts_archive_key_tree.h"

// === src/physics/rts_archive_compressed_read.cpp ===
namespace nr::physics {
using archive_detail::field;
using archive_detail::add;
namespace {
struct DecodeScratch {
    void* volatile file_word;
    void* volatile output;
    volatile std::uint32_t written;
    volatile std::uint32_t remaining;
    std::uint8_t decoder[0x3134];
};
static_assert(sizeof(DecodeScratch) == 0x3144);
static_assert(offsetof(DecodeScratch, decoder) == 0x10);
}

// rts.dll 10003B50, 67 bytes. The clamped read does not replace the caller's count word.
__declspec(noinline) std::uint32_t __cdecl rts_archive_decode_input_10003b50(void* output, std::uint32_t* count, void* data) {
    auto requested = *reinterpret_cast<volatile std::uint32_t*>(count);
    const auto remaining = field<std::uint32_t>(data, 12);
    auto* file_word = field<void*>(data);
    if (remaining < requested) requested = remaining;
    if (requested) {
        auto* file = field<void*>(file_word);
        if (rts_profile_read_file_10006680(file, output, requested) == 1) {
            field<std::uint32_t>(data, 12) = remaining - requested;
            return requested;
        }
    }
    return 0;
}

// rts.dll 10003BA0, 52 bytes. Progress is published between the DWORD and byte copies.
__declspec(noinline) void __cdecl rts_archive_decode_output_10003ba0(const void* source, std::uint32_t* count, void* data) {
    const auto bytes = *reinterpret_cast<volatile std::uint32_t*>(count);
    const auto progress = field<std::uint32_t>(data, 8);
    auto in = reinterpret_cast<std::uintptr_t>(source);
    auto out = reinterpret_cast<std::uintptr_t>(field<void*>(data, 4)) + progress;
    auto words = bytes >> 2;
    while (words--) {
        const auto value = *reinterpret_cast<const volatile std::uint32_t*>(in);
        *reinterpret_cast<volatile std::uint32_t*>(out) = value;
        in += 4;
        out += 4;
    }
    field<std::uint32_t>(data, 8) = progress + bytes;
    auto tail = bytes & 3;
    while (tail--) {
        const auto value = *reinterpret_cast<const volatile std::uint8_t*>(in++);
        *reinterpret_cast<volatile std::uint8_t*>(out++) = value;
    }
}

// rts.dll 10003A50, 247 bytes.
__declspec(noinline) std::uint32_t __stdcall rts_archive_read_compressed_10003a50(void* state, std::uint32_t* produced, void* output, std::uint32_t requested_count) {
    RtsArchiveCacheGuard cache_guard;
    DecodeScratch scratch;
    if (field<std::uint8_t>(rts_archive_decode_enabled_1003bd20)) {
        auto* cache = reinterpret_cast<RtsArchiveCacheOpaque*>(field<void*>(rts_archive_decode_cache_1003bd1c));
        if (cache) {
            if (static_cast<std::uint8_t>(cache->activate_10003760(state))) {
                const auto compressed = field<std::uint32_t>(state, 8);
                cache = reinterpret_cast<RtsArchiveCacheOpaque*>(field<void*>(rts_archive_decode_cache_1003bd1c));
                auto* file_word = add(state, 0x18);
                scratch.remaining = compressed;
                scratch.file_word = file_word;
                scratch.written = 0;
                const auto pair = rts_archive_cached_bytes_10003880(cache, reinterpret_cast<std::uintptr_t>(file_word));
                const auto offset = field<std::uint32_t>(state);
                auto* file = field<void*>(reinterpret_cast<void*>(static_cast<std::uint32_t>(pair >> 32)));
                scratch.output = reinterpret_cast<void*>(static_cast<std::uint32_t>(pair));
                nr2003::menus::seek_stream_file_10006900(file, offset);
                rts_explode_10016020(rts_archive_decode_input_10003b50, rts_archive_decode_output_10003ba0, scratch.decoder, &scratch);
            }
            const auto cursor = field<std::uint32_t>(state, 12);
            const auto size = field<std::uint32_t>(state, 4);
            if (cursor < size) {
                auto count = requested_count;
                const auto remaining = size - cursor;
                if (count >= remaining) count = remaining;
                cache = reinterpret_cast<RtsArchiveCacheOpaque*>(field<void*>(rts_archive_decode_cache_1003bd1c));
                *reinterpret_cast<volatile std::uint32_t*>(produced) = count;
                const auto pair = rts_archive_cached_bytes_10003880(cache, cursor);
                auto* input = reinterpret_cast<void*>(static_cast<std::uint32_t>(pair) + static_cast<std::uint32_t>(pair >> 32));
                rts_explode_copy_100166a0(output, input, count);
                return 1;
            }
        }
    }
    *reinterpret_cast<volatile std::uint32_t*>(produced) = 0;
    return 0;
}

// rts.dll 10003BE0, 220 bytes.
__declspec(noinline) std::uint32_t __stdcall rts_archive_read_compressed_exact_10003be0(void* state, void* output, std::uint32_t count) {
    RtsArchiveCacheGuard cache_guard;
    DecodeScratch scratch;
    if (!field<std::uint8_t>(rts_archive_decode_enabled_1003bd20)) return 0;
    auto* cache = reinterpret_cast<RtsArchiveCacheOpaque*>(field<void*>(rts_archive_decode_cache_1003bd1c));
    if (!cache) return 0;
    if (static_cast<std::uint8_t>(cache->activate_10003760(state))) {
        const auto compressed = field<std::uint32_t>(state, 8);
        cache = reinterpret_cast<RtsArchiveCacheOpaque*>(field<void*>(rts_archive_decode_cache_1003bd1c));
        auto* file_word = add(state, 0x18);
        scratch.remaining = compressed;
        scratch.file_word = file_word;
        scratch.written = 0;
        const auto pair = rts_archive_cached_bytes_10003880(cache, reinterpret_cast<std::uintptr_t>(file_word));
        const auto offset = field<std::uint32_t>(state);
        auto* file = field<void*>(reinterpret_cast<void*>(static_cast<std::uint32_t>(pair >> 32)));
        scratch.output = reinterpret_cast<void*>(static_cast<std::uint32_t>(pair));
        nr2003::menus::seek_stream_file_10006900(file, offset);
        rts_explode_10016020(rts_archive_decode_input_10003b50, rts_archive_decode_output_10003ba0, scratch.decoder, &scratch);
    }
    const auto cursor = field<std::uint32_t>(state, 12);
    const auto size = field<std::uint32_t>(state, 4);
    if (size - cursor < count) return 0;
    cache = reinterpret_cast<RtsArchiveCacheOpaque*>(field<void*>(rts_archive_decode_cache_1003bd1c));
    const auto pair = rts_archive_cached_bytes_10003880(cache, cursor);
    auto* input = reinterpret_cast<void*>(static_cast<std::uint32_t>(pair) + static_cast<std::uint32_t>(pair >> 32));
    rts_explode_copy_100166a0(output, input, count);
    return 1;
}
}

// === src/physics/rts_archive_key_storage.cpp ===
namespace nr::physics {
namespace {
using archive_detail::field;
using archive_detail::add;
void copy_forward(void* output, const void* input, std::uint32_t bytes) {
    auto destination = reinterpret_cast<std::uintptr_t>(output);
    auto source = reinterpret_cast<std::uintptr_t>(input);
    for (auto words = bytes >> 2; words != 0; --words, destination += 4, source += 4) {
        *reinterpret_cast<volatile std::uint32_t*>(destination) = *reinterpret_cast<const volatile std::uint32_t*>(source);
    }
    for (auto tail = bytes & 3u; tail != 0; --tail, ++destination, ++source) {
        *reinterpret_cast<volatile std::uint8_t*>(destination) = *reinterpret_cast<const volatile std::uint8_t*>(source);
    }
}
}

// rts.dll 1000A9A0, 57 bytes. Retain the shared buffer before the three DWORD and final WORD copies.
void* RtsArchiveKeyOpaque::copy_record_1000a9a0(void* input) {
    auto* source = *reinterpret_cast<void* volatile*>(&input);
    field<std::uint32_t>(this) = field<std::uint32_t>(source);
    auto* buffer = field<void*>(source, 4);
    field<void*>(this, 4) = buffer;
    if (buffer != nullptr) ++field<std::uint32_t>(buffer);
    for (std::uint32_t offset = 8; offset != 20; offset += 4) field<std::uint32_t>(this, offset) = field<std::uint32_t>(source, offset);
    field<std::uint16_t>(this, 20) = field<std::uint16_t>(source, 20);
    return this;
}

// rts.dll 1000A9E0, 25 bytes.
void* RtsArchiveKeyOpaque::copy_key_1000a9e0(void* input) {
    auto* source = *reinterpret_cast<void* volatile*>(&input);
    field<std::uint32_t>(this) = field<std::uint32_t>(source);
    auto* buffer = field<void*>(source, 4);
    field<void*>(this, 4) = buffer;
    if (buffer != nullptr) ++field<std::uint32_t>(buffer);
    return this;
}

// rts.dll 1000AB30, 41 bytes.
void RtsArchiveKeyOpaque::clear_key_1000ab30() {
    field<std::uint32_t>(this) = 0;
    auto* buffer = field<void*>(this, 4);
    if (buffer != nullptr) {
        const auto refs = field<std::uint32_t>(buffer) - 1;
        field<std::uint32_t>(buffer) = refs;
        if (refs == 0) rts_memory_free_1000c5b0(buffer);
    }
    field<void*>(this, 4) = nullptr;
}

// rts.dll 1000AB60, 20 bytes. The terminator store precedes the returned text pointer.
char* RtsArchiveKeyOpaque::text_1000ab60() {
    auto* buffer = field<void*>(this, 4);
    if (buffer == nullptr) return nullptr;
    const auto size = field<std::uint32_t>(this);
    auto* text = add(buffer, 8);
    field<std::uint8_t>(text, size) = 0;
    return static_cast<char*>(text);
}

// rts.dll 1000AC30, 19 bytes.
void* RtsArchiveKeyOpaque::copy_reference_1000ac30(void** input) {
    auto* buffer = *reinterpret_cast<void* volatile*>(input);
    field<void*>(this) = buffer;
    if (buffer != nullptr) ++field<std::uint32_t>(buffer);
    return this;
}

// rts.dll 1000AC50, 47 bytes.
void* RtsArchiveKeyOpaque::assign_reference_1000ac50(void** input) {
    auto* replacement = *reinterpret_cast<void* volatile*>(input);
    if (replacement != nullptr) ++field<std::uint32_t>(replacement);
    auto* current = field<void*>(this);
    if (current != nullptr) {
        const auto refs = field<std::uint32_t>(current) - 1;
        field<std::uint32_t>(current) = refs;
        if (refs == 0) rts_memory_free_1000c5b0(current);
    }
    field<void*>(this) = replacement;
    return this;
}

// rts.dll 1000AC80, 33 bytes.
void RtsArchiveKeyOpaque::clear_reference_1000ac80() {
    auto* current = field<void*>(this);
    if (current != nullptr) {
        const auto refs = field<std::uint32_t>(current) - 1;
        field<std::uint32_t>(current) = refs;
        if (refs == 0) rts_memory_free_1000c5b0(current);
    }
    field<void*>(this) = nullptr;
}

// rts.dll 1000ACB0, 25 bytes.
void __stdcall rts_archive_release_buffer_1000acb0(void* buffer) {
    if (buffer != nullptr) {
        const auto refs = field<std::uint32_t>(buffer) - 1;
        field<std::uint32_t>(buffer) = refs;
        if (refs == 0) rts_memory_free_1000c5b0(buffer);
    }
}

// rts.dll 1000ACD0, one byte. This is the complete native hook.
void __cdecl rts_archive_buffer_hook_1000acd0() {}

// rts.dll 1000ACE0, 25 bytes.
std::uint32_t __cdecl rts_archive_text_length_1000ace0(const char* text) {
    auto* current = *reinterpret_cast<const char* volatile*>(&text);
    std::uint32_t count = 0;
    if (current != nullptr) while (*reinterpret_cast<const volatile std::uint8_t*>(current++) != 0) ++count;
    return count;
}

// rts.dll 1000AD00, 35 bytes. Keep the forward DWORD copy before its BYTE tail.
void __cdecl rts_archive_copy_bytes_1000ad00(void* output, const void* input, std::uint32_t bytes) {
    const auto count = *reinterpret_cast<volatile std::uint32_t*>(&bytes);
    if (count != 0) copy_forward(output, input, count);
}

// rts.dll 1000AEA0, 17 bytes.
void* RtsArchiveKeyOpaque::retain_buffer_1000aea0(void* buffer) {
    auto* captured = *reinterpret_cast<void* volatile*>(&buffer);
    field<void*>(this) = captured;
    if (captured != nullptr) ++field<std::uint32_t>(captured);
    return this;
}

// rts.dll 1000AEC0, 59 bytes. Reload the captured fill source BYTE for every output BYTE.
void* RtsArchiveKeyOpaque::fill_buffer_1000aec0(std::int32_t capacity, const std::uint8_t* fill) {
    const auto count = *reinterpret_cast<volatile std::int32_t*>(&capacity);
    field<std::uint32_t>(this) = 0;
    field<std::int32_t>(this, 4) = count;
    if (count > 0) {
        auto* value = *reinterpret_cast<const std::uint8_t* volatile*>(&fill);
        for (std::uint32_t offset = 0; static_cast<std::int32_t>(offset) < count; ++offset) {
            auto* destination = add(this, offset + 8u);
            if (destination != nullptr) field<std::uint8_t>(destination) = *reinterpret_cast<const volatile std::uint8_t*>(value);
        }
    }
    return this;
}

// rts.dll 1000AA00, 270 bytes.
void* RtsArchiveKeyOpaque::construct_text_1000aa00(const char* text) {
    field<std::uint32_t>(this) = 0;
    field<void*>(this, 4) = nullptr;
    if (text == nullptr) return this;
    std::uint32_t len = 0;
    if (text[0] != '\0') {
        do { ++len; } while (text[len] != '\0');
    }
    const std::uint32_t capacity = (len + 16u) & ~15u;
    const std::uint8_t zero = 0;
    auto* raw = rts_profile_allocate_1000ab10(
        capacity + 8u, rts_archive_key_allocation_name_1002b478, rts_archive_key_source_name_1002b488);
    void* filled = raw != nullptr
        ? reinterpret_cast<RtsArchiveKeyOpaque*>(raw)->fill_buffer_1000aec0(static_cast<std::int32_t>(capacity), &zero)
        : nullptr;
    void* ref1 = nullptr;
    reinterpret_cast<RtsArchiveKeyOpaque*>(&ref1)->retain_buffer_1000aea0(filled);
    if (ref1 != nullptr && len != 0) copy_forward(add(ref1, 8), text, len);
    void* ref2 = nullptr;
    reinterpret_cast<RtsArchiveKeyOpaque*>(&ref2)->copy_reference_1000ac30(&ref1);
    reinterpret_cast<RtsArchiveKeyOpaque*>(&ref1)->clear_reference_1000ac80();
    reinterpret_cast<RtsArchiveKeyOpaque*>(add(this, 4))->assign_reference_1000ac50(&ref2);
    reinterpret_cast<RtsArchiveKeyOpaque*>(&ref2)->clear_reference_1000ac80();
    if (field<void*>(this, 4) != nullptr) field<std::uint32_t>(this) = len;
    return this;
}

// rts.dll 1000AD30, 186 bytes.
void** __cdecl rts_archive_allocate_text_1000ad30(void** output, const void* input, std::uint32_t length, std::uint32_t capacity) {
    if (input == nullptr) {
        *reinterpret_cast<void* volatile*>(output) = nullptr;
        return output;
    }
    void* raw = nullptr;
    const std::uint8_t zero = 0;
    void* buffer = nullptr;
    if (rts_memory_allocate_1000c530(&raw, capacity + 8u) != 0 && *reinterpret_cast<void* volatile*>(&raw) != nullptr) {
        buffer = reinterpret_cast<RtsArchiveKeyOpaque*>(*reinterpret_cast<void* volatile*>(&raw))
            ->fill_buffer_1000aec0(static_cast<std::int32_t>(capacity), &zero);
        if (buffer != nullptr) ++field<std::uint32_t>(buffer);
    } else {
        reinterpret_cast<RtsArchiveKeyOpaque*>(&buffer)->retain_buffer_1000aea0(nullptr);
    }
    if (buffer != nullptr && length != 0) {
        copy_forward(add(buffer, 8), input, length);
    }
    *reinterpret_cast<void* volatile*>(output) = buffer;
    return output;
}

}
