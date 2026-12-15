#include "../platform/msvc_alias.h"
#include "rts_streaming_source.h"
#include "../physics/rts_profile.h"
#include <cstring>
#include "../physics/rts_startup_providers.h"
#include "menus/rts_streaming_source.h"

// === src/menus/rts_streaming_source_data.cpp ===
namespace nr2003::menus {
// RTS 10025478..100254F3: three independently installed readonly tables.
const std::uintptr_t stream_buffer_table_10025478[4] = {
    reinterpret_cast<std::uintptr_t>(&retain_stream_buffer_ref_10013400),
    reinterpret_cast<std::uintptr_t>(&release_stream_buffer_ref_10013410),
    reinterpret_cast<std::uintptr_t>(&query_stream_buffer_ref_10013440),
    reinterpret_cast<std::uintptr_t>(&mark_stream_buffer_ref_10013460)
};
const std::uintptr_t stream_buffer_base_table_10025488[4] = {
    reinterpret_cast<std::uintptr_t>(&rts_profile_purecall_10016732),
    reinterpret_cast<std::uintptr_t>(&rts_profile_purecall_10016732),
    reinterpret_cast<std::uintptr_t>(&rts_profile_purecall_10016732),
    reinterpret_cast<std::uintptr_t>(&rts_profile_purecall_10016732)
};
const std::uintptr_t stream_source_table_10025498[23] = {
    reinterpret_cast<std::uintptr_t>(&clone_stream_source_100142e0),
    reinterpret_cast<std::uintptr_t>(&retain_stream_source_10014360),
    reinterpret_cast<std::uintptr_t>(&release_stream_source_10014370),
    reinterpret_cast<std::uintptr_t>(&dispose_stream_source_10014390),
    reinterpret_cast<std::uintptr_t>(&reset_stream_source_100143a0),
    reinterpret_cast<std::uintptr_t>(&read_stream_source_10014150),
    reinterpret_cast<std::uintptr_t>(&pump_stream_source_10013e50),
    reinterpret_cast<std::uintptr_t>(&pump_stream_capacity_10014140),
    reinterpret_cast<std::uintptr_t>(&set_stream_file_100143b0),
    reinterpret_cast<std::uintptr_t>(&set_stream_offset_100143c0),
    reinterpret_cast<std::uintptr_t>(&set_stream_segment_bytes_100143d0),
    reinterpret_cast<std::uintptr_t>(&get_stream_offset_100143e0),
    reinterpret_cast<std::uintptr_t>(&get_stream_total_10014410),
    reinterpret_cast<std::uintptr_t>(&set_stream_buffer_10014440),
    reinterpret_cast<std::uintptr_t>(&close_stream_source_10014490),
    reinterpret_cast<std::uintptr_t>(&stream_source_prepared_10014510),
    reinterpret_cast<std::uintptr_t>(&retain_stream_buffer_10014420),
    reinterpret_cast<std::uintptr_t>(&copy_stream_pending_10013d60),
    reinterpret_cast<std::uintptr_t>(&set_stream_callback_10013d80),
    reinterpret_cast<std::uintptr_t>(&set_stream_total_100143f0),
    reinterpret_cast<std::uintptr_t>(&get_stream_segment_bytes_10014400),
    reinterpret_cast<std::uintptr_t>(&stream_source_busy_10013c30),
    reinterpret_cast<std::uintptr_t>(&delete_stream_source_10014540)
};
NR_ASSERT_LAYOUT_32((sizeof(void*) == 4 && sizeof(stream_source_table_10025498) == 92), "");
NR_ASSERT_LAYOUT_32((sizeof(stream_buffer_table_10025478) == 16 && sizeof(stream_buffer_base_table_10025488) == 16), "");
}

// === src/menus/rts_streaming_source_pool.cpp ===
namespace nr2003::menus {

void __cdecl bind_stream_source_pool_10013b80() {
    stream_source_pool_1004ea50 = reinterpret_cast<void**>(stream_source_pool_storage_1004ea58);
}

void* __cdecl allocate_stream_source_10013c40(std::uint32_t) {
    auto pool = stream_source_pool_1004ea50;
    void* first = stream_field<void*>(pool, 0);
    if (first) stream_field<void*>(pool, 0) = static_cast<void*>(stream_field<void*>(first, 0));
    return first;
}

void __cdecl free_stream_source_10013c60(void* object, std::uint32_t) {
    auto pool = stream_source_pool_1004ea50;
    void* previous = stream_field<void*>(pool, 0);
    stream_field<void*>(pool, 0) = object;
    stream_field<void*>(object, 0) = previous;
}

}

namespace nr::physics {

void __cdecl rts_initializer_10013b70() {
    nr2003::menus::bind_stream_source_pool_10013b80();
}

}

// === src/menus/rts_streaming_source_control.cpp ===
namespace nr2003::menus {

std::uint32_t __fastcall stream_source_busy_10013c30(void* object) {
    return static_cast<std::int32_t>(stream_field<std::uint32_t>(object, 0x9ce)) > 0;
}
void __fastcall pump_stream_capacity_10014140(void* object) {
    auto bytes = stream_field<std::uint32_t>(object, 8);
    stream_method<void (__thiscall*)(void*, std::uint32_t)>(object, 6)(object, bytes);
}
// rts.dll 10014360: increment the source reference count.
__declspec(noinline) void __fastcall retain_stream_source_10014360(void* object) {
    auto* const references = reinterpret_cast<std::uint32_t*>(static_cast<std::uint8_t*>(object) + 4);
    ++*references;
}
void __fastcall release_stream_source_10014370(void* object) {
    auto references = stream_field<std::uint32_t>(object, 4) - 1;
    stream_field<std::uint32_t>(object, 4) = references;
    if (static_cast<std::int32_t>(references) <= 0)
        stream_method<void (__thiscall*)(void*)>(object, 3)(object);
}
void __fastcall dispose_stream_source_10014390(void* object) {
    if (object) stream_method<void* (__thiscall*)(void*, std::uint32_t)>(object, 22)(object, 1);
}
void __fastcall reset_stream_source_100143a0(void* object) {
    stream_field<std::uint8_t>(object, 0x9c9) = 1;
}
std::uint32_t __fastcall set_stream_file_100143b0(void* object, void*, void* file) {
    stream_field<void*>(object, 0x24) = file;
    return reinterpret_cast<std::uintptr_t>(file);
}
std::uint32_t __fastcall set_stream_offset_100143c0(void* object, void*, std::uint32_t offset) {
    stream_field<std::uint32_t>(object, 0x20) = offset;
    return offset;
}
std::uint32_t __fastcall set_stream_segment_bytes_100143d0(void* object, void*, std::uint32_t bytes) {
    stream_field<std::uint32_t>(object, 0x18) = bytes;
    return bytes;
}
std::uint32_t __fastcall get_stream_offset_100143e0(void* object) {
    return stream_field<std::uint32_t>(object, 0x20);
}
#pragma optimize("y", on)
__declspec(noinline) std::uint32_t __fastcall set_stream_total_100143f0(void* object, void*, std::uint32_t total) {
    stream_field<std::uint8_t>(object, 0x2c) = 1;
    stream_field<std::uint32_t>(object, 0x2d) = total;
    return total;
}
#pragma optimize("y", off)
std::uint32_t __fastcall get_stream_segment_bytes_10014400(void* object) {
    return stream_field<std::uint32_t>(object, 0x18);
}
std::uint32_t __fastcall get_stream_total_10014410(void* object) {
    return stream_field<std::uint32_t>(object, 0x2d);
}
#pragma optimize("y", on)
__declspec(noinline) void __fastcall copy_stream_pending_10013d60(void* object, void*, const void* source) {
    if (source) {
        stream_field<std::uint8_t>(object, 0x2c) = 0;
        std::memcpy(static_cast<std::uint8_t*>(object) + 0x4f9, source, 0x4c8);
    }
}
#pragma optimize("y", off)
#pragma optimize("y", on)
__declspec(noinline) void __fastcall set_stream_callback_10013d80(void* object, void*, void* callback) {
    stream_field<void*>(object, 0x9c1) = callback;
}
#pragma optimize("y", off)
std::uint8_t __fastcall stream_source_prepared_10014510(void* object) {
    return stream_field<std::uint8_t>(object, 0x2c);
}

}
#pragma optimize("", on)

// === src/menus/rts_streaming_source_lifetime.cpp ===
namespace nr2003::menus {

void* __fastcall construct_stream_source_10013b90(void* object, void*, std::uint32_t capacity,
    std::uint8_t repeat, std::uint8_t clone) {
    stream_field<std::uint32_t>(object, 8) = capacity;
    stream_field<std::uint32_t>(object, 4) = 1;
    stream_field<std::uint8_t>(object, 0x9d3) = 1;
    stream_field<std::uint8_t>(object, 0x9d6) = 1;
    stream_field<std::uint32_t>(object, 0xc) = 0;
    stream_field<std::uint8_t>(object, 0x9d2) = repeat;
    stream_field<std::uint32_t>(object, 0x10) = 0;
    stream_field<std::uint32_t>(object, 0x18) = 0;
    stream_field<std::uint32_t>(object, 0x1c) = 0;
    stream_field<std::uint32_t>(object, 0x20) = 0;
    stream_field<std::uint32_t>(object, 0x24) = 0;
    stream_field<std::uint32_t>(object, 0x28) = 0;
    stream_field<std::uint8_t>(object, 0x2c) = 0;
    stream_field<std::uint32_t>(object, 0x2d) = 0;
    stream_field<std::uint32_t>(object, 0x9c1) = 0;
    stream_field<std::uint32_t>(object, 0x9c5) = 0;
    stream_field<std::uint8_t>(object, 0x9c9) = 0;
    stream_field<std::uint32_t>(object, 0x9ca) = 0;
    stream_field<std::uint32_t>(object, 0x9ce) = 0;
    stream_field<std::uint8_t>(object, 0x9d4) = 0;
    stream_field<std::uint8_t>(object, 0x9d5) = 0;
    stream_field<std::uint8_t>(object, 0x9d7) = clone;
    stream_field<const std::uintptr_t*>(object, 0) = stream_source_table_10025498;
    stream_field<std::uint32_t>(object, 0x14) = 0;
    stream_field<std::uint32_t>(object, 0x31) = 0;
    stream_field<std::uint32_t>(object, 0x4f9) = 0;
    return object;
}

void __fastcall destroy_stream_source_10013c20(void* object) {
    stream_field<const std::uintptr_t*>(object, 0) = stream_source_table_10025498;
    close_stream_source_10014490(object);
}

void __fastcall close_stream_source_10014490(void* object) {
    void* file = stream_field<void*>(object, 0x24);
    stream_field<std::uint8_t>(object, 0x9d5) = 1;
    if (file) {
        nr::physics::rts_profile_close_file_10005bf0(file);
        stream_field<void*>(object, 0x24) = nullptr;
    }
    void* buffer = stream_field<void*>(object, 0x14);
    if (buffer && !stream_field<std::uint8_t>(object, 0x9d4)) {
        void* reference = stream_field<void*>(object, 0x9c5);
        if (reference) {
            stream_method<void (__thiscall*)(void*)>(reference, 3)(reference);
            stream_method<void (__thiscall*)(void*)>(reference, 1)(reference);
            stream_field<void*>(object, 0x9c5) = nullptr;
        } else {
            nr::physics::rts_memory_free_1000c5b0(buffer);
        }
        stream_field<std::uint32_t>(object, 0xc) = 0;
        stream_field<void*>(object, 0x14) = nullptr;
        stream_field<std::uint32_t>(object, 0x10) = 0;
        stream_field<std::uint8_t>(object, 0x9d3) = 1;
    }
    stream_field<std::uint8_t>(object, 0x9d5) = 0;
}

void* __fastcall delete_stream_source_10014540(void* object, void*, std::uint8_t flags) {
    destroy_stream_source_10013c20(object);
    if (flags & 1) free_stream_source_10013c60(object, 0x9d8);
    return object;
}

void* __fastcall clone_stream_source_100142e0(void* object) {
    if (!stream_field<std::uint8_t>(object, 0x9d7)) {
        stream_method<void (__thiscall*)(void*)>(object, 1)(object);
        return object;
    }
    auto result = allocate_stream_source_10013c40(0x9d8);
    if (result) result = construct_stream_source_10013b90(result, nullptr,
        stream_field<std::uint32_t>(object, 8), stream_field<std::uint8_t>(object, 0x9d2), 1);
    if (result) {
        auto block = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(object) + 0x31);
        stream_method<void (__thiscall*)(void*, const void*)>(result, 17)(result, block);
        void* callback = stream_field<void*>(object, 0x9c1);
        stream_method<void (__thiscall*)(void*, void*)>(result, 18)(result, callback);
    }
    if (!result) return nullptr;
    if (stream_field<std::uint8_t>(object, 0x2c)) {
        auto total = stream_field<std::uint32_t>(object, 0x2d);
        stream_method<void (__thiscall*)(void*, std::uint32_t)>(result, 19)(result, total);
    }
    return result;
}

void __fastcall set_stream_buffer_10014440(void* object, void*, void* buffer, std::uint32_t bytes) {
    if (stream_field<void*>(object, 0x14) && !stream_field<std::uint8_t>(object, 0x9d4))
        stream_method<void (__thiscall*)(void*)>(object, 14)(object);
    if (buffer && bytes) {
        stream_field<std::uint32_t>(object, 8) = bytes;
        stream_field<std::uint32_t>(object, 0xc) = 0;
        stream_field<void*>(object, 0x14) = buffer;
        stream_field<std::uint8_t>(object, 0x9d4) = 1;
        stream_field<std::uint32_t>(object, 0x10) = 0;
        stream_field<std::uint8_t>(object, 0x9d3) = 1;
    }
}

// rts.dll 10013400.
void __fastcall retain_stream_buffer_ref_10013400(void* object) {
    stream_field<std::uint32_t>(object, 4) = stream_field<std::uint32_t>(object, 4) + 1;
}
void __fastcall release_stream_buffer_ref_10013410(void* object) {
    auto references = stream_field<std::uint32_t>(object, 4) - 1;
    stream_field<std::uint32_t>(object, 4) = references;
    if (static_cast<std::int32_t>(references) <= 0) {
        void* buffer = stream_field<void*>(object, 8);
        if (buffer) nr::physics::rts_memory_free_1000c5b0(buffer);
        nr::physics::rts_memory_free_1000c5b0(object);
    }
}
void __fastcall query_stream_buffer_ref_10013440(void* object, void*, std::uint8_t* result) {
    auto flag = stream_field<std::uint8_t>(object, 0xc);
    *result = flag;
    if (flag) stream_method<void (__thiscall*)(void*)>(object, 1)(object);
}
void __fastcall mark_stream_buffer_ref_10013460(void* object) {
    stream_field<std::uint8_t>(object, 0xc) = 1;
}
void* __fastcall retain_stream_buffer_10014420(void* object) {
    void* reference = stream_field<void*>(object, 0x9c5);
    if (reference) stream_method<void (__thiscall*)(void*)>(reference, 0)(reference);
    return reference;
}

}

// === src/menus/rts_streaming_source_segments.cpp ===
namespace nr2003::menus {

using SegmentCallback = std::uint8_t (__thiscall*)(void*, void*, const char*, std::uint32_t);

std::uint8_t __fastcall advance_stream_segment_10013c70(void* object) {
    auto index = stream_field<std::uint32_t>(object, 0x28) + 1;
    void* callback = stream_field<void*>(object, 0x9c1);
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
        void* callback = stream_field<void*>(object, 0x9c1);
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
    void* callback = stream_field<void*>(object, 0x9c1);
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
        void* file = stream_field<void*>(object, 0x24);
        if (nr::physics::rts_profile_read_file_10006680(file, output, bytes) != 1)
            zero_stream_bytes(output, bytes);
        stream_field<std::uint32_t>(object, 0x1c) = stream_field<std::uint32_t>(object, 0x1c) + bytes;
        return;
    }
    void* file = stream_field<void*>(object, 0x24);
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

// === src/menus/rts_streaming_source_seek.cpp ===
namespace nr2003::menus {

// rts.dll 10005AF0.
std::uint32_t __cdecl seek_stream_file_direct_10005af0(void* file, std::uint32_t offset) {
    return stream_method<std::uint32_t (__thiscall*)(void*, std::uint32_t)>(file, 5)(file, offset);
}

}

// === src/menus/rts_streaming_source_pump.cpp ===
namespace nr2003::menus {

// rts.dll 10013E50..10014132.
void __fastcall pump_stream_source_10013e50(void* object, void*, std::uint32_t budget) {
    using nr::physics::rts_memory_allocate_1000c530;
    using nr::physics::rts_profile_close_file_10005bf0;
    stream_field<std::uint32_t>(object, 0x9ce) = stream_field<std::uint32_t>(object, 0x9ce) + 1;
    if (budget != 0 && stream_field<std::uint8_t>(object, 0x9d5) == 0) {
        const auto capacity = stream_field<std::uint32_t>(object, 0x8);
        if (capacity != 0 && stream_field<void*>(object, 0x14) == nullptr) {
            if (stream_field<std::uint8_t>(object, 0x9d4) != 0) {
                stream_field<std::uint32_t>(object, 0x9ce) =
                    stream_field<std::uint32_t>(object, 0x9ce) - 1;
                return;
            }
            void* buffer = nullptr;
            if (!rts_memory_allocate_1000c530(&buffer, capacity))
                buffer = nullptr;
            stream_field<void*>(object, 0x14) = buffer;
            void* ref = nullptr;
            if (rts_memory_allocate_1000c530(&ref, 0xd) && ref) {
                stream_field<const void*>(ref, 0) = stream_buffer_table_10025478;
                stream_field<void*>(ref, 8) = buffer;
                stream_field<std::uint32_t>(ref, 4) = 1;
                stream_field<std::uint8_t>(ref, 0xc) = 0;
            } else {
                ref = nullptr;
            }
            stream_field<void*>(object, 0x9c5) = ref;
        }
        if (stream_field<std::uint8_t>(object, 0x2c) == 0) {
            stream_field<std::uint32_t>(object, 0x9ca) =
                stream_field<std::uint32_t>(object, 0x9ca) + 1;
            auto* dst = reinterpret_cast<std::uint32_t*>(
                reinterpret_cast<std::uintptr_t>(object) + 0x31);
            const auto* src = reinterpret_cast<const std::uint32_t*>(
                reinterpret_cast<std::uintptr_t>(object) + 0x4f9);
            for (std::uint32_t i = 0; i < 0x132; ++i)
                dst[i] = src[i];
            stream_field<std::uint32_t>(object, 0xc) = 0;
            stream_field<std::uint8_t>(object, 0x9c9) = 1;
            stream_field<std::uint32_t>(object, 0x2d) = 0;
            stream_field<std::uint32_t>(object, 0x10) = 0;
            stream_field<std::uint32_t>(object, 0x1c) = 0;
            stream_field<std::uint32_t>(object, 0x18) = 0;
            stream_field<std::uint32_t>(object, 0x20) = 0;
            stream_field<std::uint8_t>(object, 0x9d3) = 1;
            stream_field<std::uint32_t>(object, 0x28) = 0xffffffffu;
            stream_field<std::uint8_t>(object, 0x9d6) = 1;
            prepare_stream_segments_10013cc0(object);
            stream_field<std::uint32_t>(object, 0x9ca) =
                stream_field<std::uint32_t>(object, 0x9ca) - 1;
        }
        if (stream_field<std::uint8_t>(object, 0x9c9) != 0) {
            stream_field<std::uint32_t>(object, 0x9ca) =
                stream_field<std::uint32_t>(object, 0x9ca) + 1;
            if (void* file = stream_field<void*>(object, 0x24))
                rts_profile_close_file_10005bf0(file);
            stream_field<std::uint32_t>(object, 0xc) = 0;
            stream_field<void*>(object, 0x24) = nullptr;
            stream_field<std::uint32_t>(object, 0x10) = 0;
            stream_field<std::uint32_t>(object, 0x1c) = 0;
            stream_field<std::uint32_t>(object, 0x18) = 0;
            stream_field<std::uint32_t>(object, 0x20) = 0;
            stream_field<std::uint32_t>(object, 0x28) = 0xffffffffu;
            advance_stream_segment_10013c70(object);
            if (void* file = stream_field<void*>(object, 0x24))
                seek_stream_file_10006900(file, stream_field<std::uint32_t>(object, 0x20));
            stream_field<std::uint8_t>(object, 0x9c9) = 0;
            stream_field<std::uint8_t>(object, 0x9d3) = 1;
            stream_field<std::uint32_t>(object, 0x9ca) =
                stream_field<std::uint32_t>(object, 0x9ca) - 1;
        }
        auto write_pos = stream_field<std::uint32_t>(object, 0x10);
        const auto read_pos = stream_field<std::uint32_t>(object, 0xc);
        if (static_cast<std::int32_t>(stream_field<std::uint32_t>(object, 0x28)) <
            static_cast<std::int32_t>(stream_field<std::uint32_t>(object, 0x31))) {
            for (;;) {
                std::uint32_t transferred = 0;
                bool segment_done = false;
                std::uint32_t available = 0;
                if (stream_field<std::uint8_t>(object, 0x9d3) != 0) {
                    available = stream_field<std::uint32_t>(object, 0x8) - 1;
                    stream_field<std::uint8_t>(object, 0x9d3) = 0;
                } else if (read_pos > write_pos) {
                    available = read_pos - write_pos - 1;
                } else {
                    available = stream_field<std::uint32_t>(object, 0x8) - write_pos + read_pos - 1;
                }
                if (available > budget)
                    available = budget;
                const auto segment_remaining =
                    stream_field<std::uint32_t>(object, 0x18) -
                    stream_field<std::uint32_t>(object, 0x1c);
                if (available > segment_remaining) {
                    available = segment_remaining;
                    segment_done = true;
                }
                if (available != 0) {
                    transferred = available;
                    const auto seek_offset =
                        stream_field<std::uint32_t>(object, 0x20) +
                        stream_field<std::uint32_t>(object, 0x1c);
                    if (seek_stream_file_10006900(stream_field<void*>(object, 0x24), seek_offset)) {
                        auto* base = static_cast<std::uint8_t*>(static_cast<void*>(stream_field<void*>(object, 0x14)));
                        if (read_pos > write_pos) {
                            read_stream_segment_10013d90(object, nullptr, base + write_pos, available);
                            write_pos += available;
                        } else {
                            const auto ring_size = stream_field<std::uint32_t>(object, 0x8);
                            const auto tail = ring_size - write_pos;
                            if (available <= tail) {
                                read_stream_segment_10013d90(object, nullptr, base + write_pos, available);
                                write_pos = (write_pos + available) % ring_size;
                            } else {
                                read_stream_segment_10013d90(object, nullptr, base + write_pos, tail);
                                read_stream_segment_10013d90(object, nullptr, base, available - tail);
                                write_pos = available - tail;
                            }
                        }
                    }
                }
                if (!segment_done)
                    break;
                if (void* file = stream_field<void*>(object, 0x24)) {
                    rts_profile_close_file_10005bf0(file);
                    stream_field<void*>(object, 0x24) = nullptr;
                }
                budget -= transferred;
                if (!advance_stream_segment_10013c70(object))
                    break;
            }
        }
        stream_field<std::uint32_t>(object, 0x10) = write_pos;
    }
    if (stream_field<std::uint8_t>(object, 0x9d6) != 0) {
        if (void* callback = stream_field<void*>(object, 0x9c1)) {
            stream_method<void (__thiscall*)(void*)>(callback, 3)(callback);
            stream_field<std::uint8_t>(object, 0x9d6) = 0;
        }
    }
    stream_field<std::uint32_t>(object, 0x9ce) = stream_field<std::uint32_t>(object, 0x9ce) - 1;
}

}

// === src/menus/rts_streaming_source_read.cpp ===
namespace nr2003::menus {

// rts.dll 10014150..100142D0.
std::uint32_t __fastcall read_stream_source_10014150(
    void* object, void*, void** output_ptr, std::uint32_t max_bytes,
    std::uint32_t alignment, std::uint32_t* out_read) {
    auto copy_bytes = [](std::uint8_t* dst, const std::uint8_t* src, std::uint32_t count) {
        for (std::uint32_t i = 0; i < count; ++i)
            dst[i] = src[i];
    };
    if (stream_field<std::uint32_t>(object, 0x9ca) != 0 ||
        stream_field<std::uint8_t>(object, 0x9d5) != 0 ||
        stream_field<void*>(object, 0x14) == nullptr ||
        stream_field<std::uint8_t>(object, 0x9d3) != 0) {
        *out_read = 0;
        return 1;
    }
    const auto read_pos = stream_field<std::uint32_t>(object, 0xc);
    const auto write_pos = stream_field<std::uint32_t>(object, 0x10);
    const auto ring_size = stream_field<std::uint32_t>(object, 0x8);
    const auto* base = static_cast<const std::uint8_t*>(static_cast<void*>(stream_field<void*>(object, 0x14)));
    std::uint32_t available = (read_pos <= write_pos)
        ? (write_pos - read_pos)
        : (ring_size - read_pos + write_pos);
    if (available > max_bytes)
        available = max_bytes;
    if (alignment > 1)
        available &= ~(alignment - 1);
    *out_read = available;
    if (available == 0) {
        if (stream_field<std::uint32_t>(object, 0x18) ==
                stream_field<std::uint32_t>(object, 0x1c) &&
            stream_field<std::uint8_t>(object, 0x9d2) == 0) {
            return 0;
        }
        return 1;
    }
    auto* dst = static_cast<std::uint8_t*>(*output_ptr);
    if (read_pos < write_pos) {
        if (dst)
            copy_bytes(dst, base + read_pos, available);
        stream_field<std::uint32_t>(object, 0xc) = read_pos + available;
        return 1;
    }
    const auto tail = ring_size - read_pos;
    if (available <= tail) {
        if (dst)
            copy_bytes(dst, base + read_pos, available);
        stream_field<std::uint32_t>(object, 0xc) = (read_pos + available) % ring_size;
        return 1;
    }
    if (dst) {
        copy_bytes(dst, base + read_pos, tail);
        copy_bytes(dst + tail, base, available - tail);
    }
    stream_field<std::uint32_t>(object, 0xc) = available - tail;
    return 1;
}

}
