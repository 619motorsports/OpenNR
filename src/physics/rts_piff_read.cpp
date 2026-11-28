#include "rts_piff_read.h"
#include "rts_archive_manager.h"
#include "../menus/rts_streaming_source.h"
#include <intrin.h>

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr::physics {
using nr2003::menus::seek_stream_file_10006900;

namespace {
using Word = std::uint32_t;

constexpr Word header_bytes = 12;
constexpr Word pad_mask = 3;

struct HeaderWords {
    Word secondary;
    Word identifier;
};
}

// rts.dll 1000D4C0. Save the file and position, but reload each output pointer.
__declspec(noinline) std::uint32_t __cdecl rts_piff_peek_1000d4c0(
    std::uint32_t*, std::uint32_t*, std::int32_t*, void*) {
    const auto* const homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    void* const file = reinterpret_cast<void*>(homes[3]);
    const Word position = rts_archive_file_position_100060d0(file);
    if (rts_archive_read_uint32_100067e0(file, reinterpret_cast<void*>(homes[0])) != 1) return 0;
    if (rts_archive_read_uint32_100067e0(file, reinterpret_cast<void*>(homes[1])) != 1) return 0;
    if (rts_file_read_int32_10006780(file, reinterpret_cast<void*>(homes[2])) != 1) return 0;
    return seek_stream_file_10006900(file, position) == 1;
}

// rts.dll 1000D530. A failed scalar read stops the read at that point.
__declspec(noinline) std::uint32_t __cdecl rts_piff_header_1000d530(
    std::uint32_t*, std::uint32_t*, std::int32_t*, void*) {
    const auto* const homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    void* const identifier = reinterpret_cast<void*>(homes[0]);
    void* const file = reinterpret_cast<void*>(homes[3]);
    if (rts_archive_read_uint32_100067e0(file, identifier) != 1) return 0;
    if (rts_archive_read_uint32_100067e0(file, reinterpret_cast<void*>(homes[1])) != 1) return 0;
    return rts_file_read_int32_10006780(file, reinterpret_cast<void*>(homes[2])) == 1;
}

// rts.dll 1000D630. The file and count homes become the remaining and child size words.
__declspec(noinline) std::uint32_t __cdecl rts_piff_parse_1000d630(
    void*, RtsPiffParseEntry*, std::int32_t, void*) {
    auto* const homes = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    volatile Word& child_size = homes[2];
    volatile Word& remaining = homes[3];
    void* const file = reinterpret_cast<void*>(remaining);
    struct {
        volatile HeaderWords child;
        volatile HeaderWords container;
    } headers;

    if (rts_piff_header_1000d530(const_cast<Word*>(&headers.container.identifier),
            const_cast<Word*>(&headers.container.secondary),
            reinterpret_cast<std::int32_t*>(const_cast<Word*>(&remaining)), file) == 0)
        return 0;

    const auto count = static_cast<std::int32_t>(child_size);
    while (static_cast<std::int32_t>(remaining) > 0) {
        if (rts_piff_peek_1000d4c0(const_cast<Word*>(&headers.child.identifier),
                const_cast<Word*>(&headers.child.secondary),
                reinterpret_cast<std::int32_t*>(const_cast<Word*>(&child_size)), file) == 0)
            return 0;

        remaining = remaining - header_bytes;
        const Word payload_start = rts_archive_file_position_100060d0(file) + header_bytes;
        const auto size = static_cast<std::int32_t>(child_size);
        if (size > static_cast<std::int32_t>(remaining)) return 0;

        auto* const entries = reinterpret_cast<RtsPiffParseEntry*>(homes[1]);
        const Word secondary = headers.child.secondary;
        void* const context = reinterpret_cast<void*>(homes[0]);
        const Word identifier = headers.child.identifier;
        if (rts_piff_dispatch_1000d750(context, identifier, secondary, size, entries, count, file) == 0)
            return 0;

        const Word consumed = rts_archive_file_position_100060d0(file) - payload_start;
        Word accounted = child_size;
        if (consumed != accounted) return 0;

        const Word extra = accounted & pad_mask;
        std::uint32_t status = 1;
        if (extra != 0) {
            status = rts_file_seek_current_10006800(file, static_cast<std::int32_t>(4u - extra)) != 0;
            accounted = (child_size + pad_mask) & ~pad_mask;
            child_size = accounted;
        }
        remaining = remaining - accounted;
        if (status == 0) return 0;
    }
    return 1;
}

// rts.dll 1000D750. The first match wins, even if its callback is null or fails.
__declspec(noinline) std::uint32_t __cdecl rts_piff_dispatch_1000d750(
    void*, std::uint32_t, std::uint32_t, std::int32_t, RtsPiffParseEntry*, std::int32_t, void*) {
    const auto* const homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const auto count = static_cast<std::int32_t>(homes[5]);
    auto* const entries = reinterpret_cast<RtsPiffParseEntry*>(homes[4]);
    const Word identifier = homes[1];
    const volatile RtsPiffParseEntry* const list = entries;

    std::int32_t index = 0;
    while (index < count && list[index].identifier != identifier) ++index;
    if (index == count) {
        index = 0;
        while (index < count && list[index].identifier != 0) ++index;
    }
    if (index < count) {
        const auto callback = list[index].callback;
        void* const file = reinterpret_cast<void*>(homes[6]);
        if (callback == nullptr) {
            return rts_piff_parse_1000d630(reinterpret_cast<void*>(homes[0]), entries, count, file);
        }
        const auto size = static_cast<std::int32_t>(homes[3]);
        const Word secondary = homes[2];
        void* const context = reinterpret_cast<void*>(homes[0]);
        return callback(context, identifier, secondary, size, file);
    }
    const auto size = static_cast<std::int32_t>(homes[3]);
    void* const file = reinterpret_cast<void*>(homes[6]);
    return rts_file_seek_current_10006800(file, size);
}

}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
