#pragma once
#include "../platform/msvc_alias.h"
#include <cstdint>
namespace nr2003::network {
// The by-value packet size follows native stack allocation and RET 10C0.
struct ProtocolNativePacket10b4 { std::uint8_t bytes[0x10b4]; };
NR_ASSERT_LAYOUT_32((sizeof(ProtocolNativePacket10b4) == 0x10b4), "");
extern "C" std::uint32_t __cdecl worker_protocol_handler_006e1420(void*,void*,void*,void*);
extern "C" std::uint32_t __cdecl worker_protocol_handler_006e13ac(void*,void*,void*,void*);
std::uint32_t __fastcall lower_protocol_006652b0(void*, void*, std::uint32_t, std::uint32_t);
void __fastcall lower_protocol_0062e820(void*, void*, std::uint32_t);
std::uint32_t __fastcall lower_protocol_0066f490(void*, void*, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall lower_protocol_0066f500(void*, void*, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall lower_protocol_0066f630(void*, void*, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall lower_protocol_0066f6a0(void*, void*, std::uint32_t, std::uint32_t);
extern "C" std::uint8_t worker_protocol_view_006fcc4c[];
std::uint32_t __fastcall lower_protocol_0065f320(void*, void*);
extern "C" std::uint8_t worker_protocol_view_006fcc3c[];
std::uint32_t __fastcall lower_protocol_006724d0(void*, void*, std::uint32_t);
std::uint8_t __fastcall lower_protocol_0065f430(void*, void*, std::uint32_t);
std::uint32_t __fastcall lower_protocol_006657d0(void*, void*, std::uint32_t);
std::uint32_t __fastcall lower_protocol_0066bf70(void*, void*, std::uint32_t);
extern "C" std::uint32_t __cdecl worker_protocol_handler_006e13f3(void*,void*,void*,void*);
std::uint32_t __fastcall lower_protocol_00658c10(void*, void*, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall lower_protocol_00658e80(void*, void*, std::uint32_t);
std::uint32_t __fastcall lower_protocol_00658e70(void*, void*, std::uint32_t);
std::uint32_t __cdecl lower_protocol_00696800(std::uint32_t);
std::uint32_t __fastcall lower_protocol_00658ee0(void*, void*, std::uint32_t, std::uint32_t);
extern "C" const std::uint8_t worker_protocol_view_006fc618[];
std::uint32_t __fastcall lower_protocol_00658db0(void*, void*, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall lower_protocol_006a0bf0(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall lower_protocol_00658c60(void*, void*);
std::uint32_t __fastcall lower_protocol_0066a5e0(void*, void*, std::uint32_t);
void* __cdecl lower_protocol_00630d50(void* destination, const void* source, std::uint32_t count);
std::uint32_t __fastcall lower_protocol_00665cb0(void*, void*, std::uint32_t, std::uint32_t, ProtocolNativePacket10b4, std::uint32_t);
std::uint32_t __fastcall lower_protocol_00659070(void*, void*, std::uint32_t, std::uint32_t);
extern "C" std::uint32_t __cdecl worker_protocol_handler_006e1408(void*,void*,void*,void*);
std::uint32_t __fastcall lower_protocol_006a1040(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall lower_protocol_0069ee00(void*, void*, std::uint32_t, std::uint32_t);
}
