#include "rts_streaming_source.h"
#include "../physics/rts_startup_providers.h"

namespace nr2003::menus {

using SegmentCallback = std::uint8_t (__thiscall*)(void*, void*, const char*, std::uint32_t);

std::uint8_t __fastcall advance_stream_segment_10013c70(void* object) {
    auto index = stream_field<std::uint32_t>(object, 0x28) + 1;
    auto callback = stream_field<void*>(object, 0x9c1);
    stream_field<std::uint32_t>(object, 0x28) = index;
    if (callback && static_cast<std::int32_t>(index) <
        static_cast<std::int32_t>(stream_field<std::uint32_t>(object, 0x31))) {
        auto token = stream_field<std::uint32_t>(object, 0x435 + index * 4);
        auto name = reinterpret_cast<const char*>(reinterpret_cast<std::uintptr_t>(object) + 0x35 + (index << 6));
        if (stream_method<SegmentCallback>(callback, 1)(callback, object, name, token)) {
            stream_field<std::uint32_t>(object, 0x1c) = 0;
            return 1;
        }
    }
    stream_field<std::uint32_t>(object, 0x28) = stream_field<std::uint32_t>(object, 0x31);
    return 0;
}

void __fastcall prepare_stream_segments_10013cc0(void* object) {
    if (!stream_field<void*>(object, 0x9c1)) return;
    auto count = stream_field<std::uint32_t>(object, 0x31);
    stream_field<std::uint32_t>(object, 0x2d) = 0;
    for (std::uint32_t index = 0; static_cast<std::int32_t>(index) < static_cast<std::int32_t>(count); ++index) {
        auto callback = stream_field<void*>(object, 0x9c1);
        auto token = stream_field<std::uint32_t>(object, 0x435 + index * 4);
        auto name = reinterpret_cast<const char*>(reinterpret_cast<std::uintptr_t>(object) + 0x35 + (index << 6));
        if (stream_method<SegmentCallback>(callback, 0)(callback, object, name, token)) {
            auto bytes = stream_field<std::uint32_t>(object, 0x18);
            stream_field<std::uint32_t>(object, 0x2d) = stream_field<std::uint32_t>(object, 0x2d) + bytes;
            stream_field<std::uint32_t>(object, 0x479 + index * 4) = bytes;
            stream_field<std::uint32_t>(object, 0x4b9 + index * 4) = stream_field<std::uint32_t>(object, 0x20);
        } else {
            stream_field<std::uint32_t>(object, 0x479 + index * 4) = 0;
            stream_field<std::uint32_t>(object, 0x4b9 + index * 4) = 0;
        }
        count = stream_field<std::uint32_t>(object, 0x31);
    }
    auto total = stream_field<std::uint32_t>(object, 0x2d);
    auto callback = stream_field<void*>(object, 0x9c1);
    auto token = stream_field<std::uint32_t>(object, 0x475);
    auto notify = stream_method<void (__thiscall*)(void*, std::uint32_t, std::uint32_t)>(callback, 2);
    stream_field<std::uint8_t>(object, 0x2c) = 1;
    notify(callback, token, total);
}

static inline void zero_stream_bytes(void* output, std::uint32_t bytes) {
    auto words = bytes >> 2;
    for (std::uint32_t index = 0; index != words; ++index)
        stream_field<std::uint32_t>(output, index * 4) = 0;
    for (std::uint32_t index = words * 4; index != bytes; ++index)
        stream_field<std::uint8_t>(output, index) = 0;
}

void __fastcall read_stream_segment_10013d90(void* object, void*, void* output, std::uint32_t bytes) {
    auto consumed = stream_field<std::uint32_t>(object, 0x1c);
    auto remaining = stream_field<std::uint32_t>(object, 0x18) - consumed;
    if (bytes <= remaining) {
        auto file = stream_field<void*>(object, 0x24);
        if (nr::physics::rts_profile_read_file_10006680(file, output, bytes) != 1)
            zero_stream_bytes(output, bytes);
        stream_field<std::uint32_t>(object, 0x1c) = stream_field<std::uint32_t>(object, 0x1c) + bytes;
        return;
    }
    auto file = stream_field<void*>(object, 0x24);
    if (nr::physics::rts_profile_read_file_10006680(file, output, remaining)) {
        auto offset = stream_field<std::uint32_t>(object, 0x20);
        auto tail = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(output) + remaining);
        if (!seek_stream_file_10006900(file, offset) ||
            !nr::physics::rts_profile_read_file_10006680(file, tail, bytes - remaining))
            zero_stream_bytes(tail, bytes - remaining);
    } else {
        zero_stream_bytes(output, remaining);
    }
    stream_field<std::uint32_t>(object, 0x1c) = bytes - remaining;
}

}
