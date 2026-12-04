#pragma once
#include <cstdint>
#include "worker_packet_protocol_dependencies.h"
namespace nr2003::network {
std::uint32_t __fastcall reset_protocol_stream_00658bd0(void*,void*);
std::uint32_t __fastcall detach_protocol_stream_00658c00(void*,void*);
std::uint32_t __fastcall ensure_protocol_stream_00658ca0(void*,void*,std::uint32_t);
std::uint32_t __fastcall grow_protocol_stream_00658d10(void*,void*,std::uint32_t);
std::uint32_t __fastcall write_protocol_stream_byte_00658e40(void*,void*,std::uint32_t);
std::uint32_t __fastcall write_protocol_stream_length_00658ea0(void*,void*,std::uint32_t,std::uint32_t);
std::uint32_t __fastcall construct_protocol_result_0064def0(void*,void*,std::uint32_t,std::uint32_t,std::uint32_t);
std::uint32_t __fastcall destroy_protocol_result_0064df80(void*,void*);
std::uint32_t __fastcall construct_owned_protocol_result_0064dfa0(void*,void*,std::uint32_t,std::uint32_t,std::uint32_t);
std::uint32_t __fastcall destroy_owned_protocol_result_0064dff0(void*,void*);
std::uint32_t __fastcall delete_owned_protocol_result_0064dfd0(void*,void*,std::uint32_t);
std::uint32_t __fastcall delete_protocol_result_0064de40(void*,void*,std::uint32_t);
std::uint32_t __fastcall delete_protocol_stream_00658c40(void*,void*,std::uint32_t);
extern "C" std::uint8_t protocol_stream_view_006fcbd8[];
extern "C" std::uint32_t __cdecl protocol_stream_handler_006df326(void*,void*,void*,void*);
extern "C" std::uint32_t __cdecl protocol_stream_handler_006deb68(void*,void*,void*,void*);
namespace protocol_stream_detail {
struct Locator;
using DeletingDestructor = std::uint32_t (__fastcall*)(void*, void*, std::uint32_t);

struct Table {
    const Locator* locator;
    DeletingDestructor slots[1];
};

struct BufferTables {
    Table byte_buffer;
    Table offset_byte_buffer;
};

extern const Table ref_count_table_006fc670;
extern const BufferTables buffer_tables_006fcb54;
}

// Objects store slot zero, not the address of the locator or of a pointer cell.
inline constexpr auto& protocol_stream_view_006fc674 = protocol_stream_detail::ref_count_table_006fc670.slots;
inline constexpr auto& protocol_stream_view_006fcb58 = protocol_stream_detail::buffer_tables_006fcb54.byte_buffer.slots;
inline constexpr auto& protocol_stream_view_006fcb60 = protocol_stream_detail::buffer_tables_006fcb54.offset_byte_buffer.slots;
}
