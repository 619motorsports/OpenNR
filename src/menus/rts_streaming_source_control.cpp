#include "rts_streaming_source.h"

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
__declspec(naked) void __fastcall copy_stream_pending_10013d60(void*, void*, const void*) {
    __asm {
        push esi
        mov esi, [esp+8]
        test esi, esi
        jz pending_done
        push edi
        mov byte ptr [ecx+2ch], 0
        lea edi, [ecx+4f9h]
        mov ecx, 132h
        rep movsd
        pop edi
    pending_done:
        pop esi
        ret 4
    }
}
#pragma optimize("y", on)
__declspec(noinline) void __fastcall set_stream_callback_10013d80(void* object, void*, void* callback) {
    stream_field<void*>(object, 0x9c1) = callback;
}
#pragma optimize("y", off)
std::uint8_t __fastcall stream_source_prepared_10014510(void* object) {
    return stream_field<std::uint8_t>(object, 0x2c);
}

}
