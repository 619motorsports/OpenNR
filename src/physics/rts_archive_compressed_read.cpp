#include "rts_archive_file.h"
#include "../menus/rts_streaming_source.h"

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
__declspec(noinline) std::uint32_t __cdecl rts_archive_decode_input_10003b50(void*, std::uint32_t*, void*) {
    volatile std::uint32_t* words;
    __asm {
        lea eax, [ebp + 8]
        mov words, eax
    }
    auto* count = reinterpret_cast<std::uint32_t*>(words[1]);
    auto* data = reinterpret_cast<void*>(words[2]);
    auto requested = *reinterpret_cast<volatile std::uint32_t*>(count);
    const auto remaining = field<std::uint32_t>(data, 12);
    auto* file_word = field<void*>(data);
    if (remaining < requested) requested = remaining;
    if (requested) {
        auto* output = reinterpret_cast<void*>(words[0]);
        auto* file = field<void*>(file_word);
        if (rts_profile_read_file_10006680(file, output, requested) == 1) {
            field<std::uint32_t>(data, 12) = remaining - requested;
            return requested;
        }
    }
    return 0;
}

// rts.dll 10003BA0, 52 bytes. Progress is published between the DWORD and byte copies.
__declspec(noinline) void __cdecl rts_archive_decode_output_10003ba0(const void*, std::uint32_t*, void*) {
    volatile std::uint32_t* incoming;
    __asm {
        lea eax, [ebp + 8]
        mov incoming, eax
    }
    auto* count = reinterpret_cast<std::uint32_t*>(incoming[1]);
    auto* data = reinterpret_cast<void*>(incoming[2]);
    const auto bytes = *reinterpret_cast<volatile std::uint32_t*>(count);
    const auto progress = field<std::uint32_t>(data, 8);
    auto in = static_cast<std::uintptr_t>(incoming[0]);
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

// rts.dll 10003A50, 247 bytes. All four incoming words retain their original stack identity.
__declspec(noinline) std::uint32_t __stdcall rts_archive_read_compressed_10003a50(void*, std::uint32_t*, void*, std::uint32_t) {
    volatile std::uint32_t* words;
    __asm {
        lea eax, [ebp + 8]
        mov words, eax
    }
    DecodeScratch scratch;
    if (field<std::uint8_t>(rts_archive_decode_enabled_1003bd20)) {
        auto* cache = reinterpret_cast<RtsArchiveCacheOpaque*>(field<void*>(rts_archive_decode_cache_1003bd1c));
        if (cache) {
            auto* state = reinterpret_cast<void*>(words[0]);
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
                auto count = words[3];
                const auto remaining = size - cursor;
                if (count >= remaining) count = remaining;
                auto* produced = reinterpret_cast<std::uint32_t*>(words[1]);
                cache = reinterpret_cast<RtsArchiveCacheOpaque*>(field<void*>(rts_archive_decode_cache_1003bd1c));
                *reinterpret_cast<volatile std::uint32_t*>(produced) = count;
                const auto pair = rts_archive_cached_bytes_10003880(cache, cursor);
                auto* output = reinterpret_cast<void*>(words[2]);
                auto* input = reinterpret_cast<void*>(static_cast<std::uint32_t>(pair) + static_cast<std::uint32_t>(pair >> 32));
                rts_explode_copy_100166a0(output, input, count);
                return 1;
            }
        }
    }
    field<std::uint32_t>(reinterpret_cast<void*>(words[1])) = 0;
    return 0;
}

// rts.dll 10003BE0, 220 bytes. The shared decoder packet remains adjacent to its work area.
__declspec(noinline) std::uint32_t __stdcall rts_archive_read_compressed_exact_10003be0(void*, void*, std::uint32_t) {
    volatile std::uint32_t* words;
    __asm {
        lea eax, [ebp + 8]
        mov words, eax
    }
    DecodeScratch scratch;
    if (!field<std::uint8_t>(rts_archive_decode_enabled_1003bd20)) return 0;
    auto* cache = reinterpret_cast<RtsArchiveCacheOpaque*>(field<void*>(rts_archive_decode_cache_1003bd1c));
    if (!cache) return 0;
    auto* state = reinterpret_cast<void*>(words[0]);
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
    const auto count = words[2];
    if (size - cursor < count) return 0;
    cache = reinterpret_cast<RtsArchiveCacheOpaque*>(field<void*>(rts_archive_decode_cache_1003bd1c));
    const auto pair = rts_archive_cached_bytes_10003880(cache, cursor);
    auto* output = reinterpret_cast<void*>(words[1]);
    auto* input = reinterpret_cast<void*>(static_cast<std::uint32_t>(pair) + static_cast<std::uint32_t>(pair >> 32));
    rts_explode_copy_100166a0(output, input, count);
    return 1;
}
}
