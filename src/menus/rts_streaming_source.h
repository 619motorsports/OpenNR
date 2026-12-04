#pragma once

#include <cstdint>
#include <cstddef>

namespace nr2003::menus {

// Exact native tables and pool storage. The pool contains sixteen 0x9D8-byte slots.
extern const std::uintptr_t stream_source_table_10025498[23];
extern const std::uintptr_t stream_buffer_table_10025478[4];
extern const std::uintptr_t stream_buffer_base_table_10025488[4];
extern void** stream_source_pool_1004ea50;
extern std::uint8_t stream_source_pool_storage_1004ea58[0x9d90];

template<class T> inline volatile T& stream_field(void* object, std::uint32_t offset) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(object) + offset);
}
template<class F> inline F stream_method(void* object, std::uint32_t slot) {
    auto table = stream_field<const std::uintptr_t*>(object, 0);
    return reinterpret_cast<F>(table[slot]);
}

void __cdecl initialize_stream_pool_10013b00();
void __cdecl stream_pool_exit_10013b60();
std::int32_t __cdecl register_stream_pool_exit_10013b50();
void* __fastcall construct_stream_source_10013b90(void*, void*, std::uint32_t, std::uint8_t, std::uint8_t);
void __fastcall destroy_stream_source_10013c20(void*);
void* __cdecl allocate_stream_source_10013c40(std::uint32_t);
void __cdecl free_stream_source_10013c60(void*, std::uint32_t);
void __cdecl bind_stream_source_pool_10013b80();
std::uint32_t __fastcall stream_source_busy_10013c30(void*);
std::uint8_t __fastcall advance_stream_segment_10013c70(void*);
void __fastcall prepare_stream_segments_10013cc0(void*);
void __fastcall copy_stream_pending_10013d60(void*, void*, const void*);
void __fastcall set_stream_callback_10013d80(void*, void*, void*);
void __fastcall read_stream_segment_10013d90(void*, void*, void*, std::uint32_t);
void __fastcall pump_stream_source_10013e50(void*, void*, std::uint32_t);
void __fastcall pump_stream_capacity_10014140(void*);
std::uint32_t __fastcall read_stream_source_10014150(void*, void*, void**, std::uint32_t, std::uint32_t, std::uint32_t*);
void* __fastcall clone_stream_source_100142e0(void*);
void __fastcall retain_stream_source_10014360(void*);
void __fastcall release_stream_source_10014370(void*);
void __fastcall dispose_stream_source_10014390(void*);
void __fastcall reset_stream_source_100143a0(void*);
std::uint32_t __fastcall set_stream_file_100143b0(void*, void*, void*);
std::uint32_t __fastcall set_stream_offset_100143c0(void*, void*, std::uint32_t);
std::uint32_t __fastcall set_stream_segment_bytes_100143d0(void*, void*, std::uint32_t);
std::uint32_t __fastcall get_stream_offset_100143e0(void*);
std::uint32_t __fastcall set_stream_total_100143f0(void*, void*, std::uint32_t);
std::uint32_t __fastcall get_stream_segment_bytes_10014400(void*);
std::uint32_t __fastcall get_stream_total_10014410(void*);
void* __fastcall retain_stream_buffer_10014420(void*);
void __fastcall set_stream_buffer_10014440(void*, void*, void*, std::uint32_t);
void __fastcall close_stream_source_10014490(void*);
std::uint8_t __fastcall stream_source_prepared_10014510(void*);
void* __fastcall delete_stream_source_10014540(void*, void*, std::uint8_t);
void __fastcall retain_stream_buffer_ref_10013400(void*);
void __fastcall release_stream_buffer_ref_10013410(void*);
void __fastcall query_stream_buffer_ref_10013440(void*, void*, std::uint8_t*);
void __fastcall mark_stream_buffer_ref_10013460(void*);
std::uint32_t __cdecl seek_stream_file_direct_10005af0(void*, std::uint32_t);
std::uint32_t __cdecl seek_stream_file_10006900(void*, std::uint32_t);

}
