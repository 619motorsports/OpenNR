#include "rts_streaming_source.h"
#include "../physics/rts_profile.h"
#include "../physics/rts_startup_providers.h"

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
    auto file = stream_field<void*>(object, 0x24);
    stream_field<std::uint8_t>(object, 0x9d5) = 1;
    if (file) {
        nr::physics::rts_profile_close_file_10005bf0(file);
        stream_field<void*>(object, 0x24) = nullptr;
    }
    auto buffer = stream_field<void*>(object, 0x14);
    if (buffer && !stream_field<std::uint8_t>(object, 0x9d4)) {
        auto reference = stream_field<void*>(object, 0x9c5);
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
        auto callback = stream_field<void*>(object, 0x9c1);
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

void __fastcall retain_stream_buffer_ref_10013400(void* object) {
    __asm {
        MOV EAX,object
        INC dword ptr [EAX + 4]
    }
}
void __fastcall release_stream_buffer_ref_10013410(void* object) {
    auto references = stream_field<std::uint32_t>(object, 4) - 1;
    stream_field<std::uint32_t>(object, 4) = references;
    if (static_cast<std::int32_t>(references) <= 0) {
        auto buffer = stream_field<void*>(object, 8);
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
    auto reference = stream_field<void*>(object, 0x9c5);
    if (reference) stream_method<void (__thiscall*)(void*)>(reference, 0)(reference);
    return reference;
}

}
