#pragma once
#include "../platform/msvc_alias.h"
#include <cstdint>
namespace nr::physics {
using RtsPiffCallback = std::uint32_t (__cdecl*)(void*, std::uint32_t, std::uint32_t, std::int32_t, void*);
struct RtsPiffParseEntry {
    std::uint32_t identifier;
    RtsPiffCallback callback;
};
NR_ASSERT_LAYOUT_32((sizeof(RtsPiffParseEntry) == 8), "");
std::uint32_t __cdecl rts_piff_peek_1000d4c0(std::uint32_t*, std::uint32_t*, std::int32_t*, void*);
std::uint32_t __cdecl rts_piff_header_1000d530(std::uint32_t*, std::uint32_t*, std::int32_t*, void*);
std::uint32_t __cdecl rts_piff_parse_1000d630(void*, RtsPiffParseEntry*, std::int32_t, void*);
std::uint32_t __cdecl rts_piff_dispatch_1000d750(void*, std::uint32_t, std::uint32_t, std::int32_t, RtsPiffParseEntry*, std::int32_t, void*);
std::uint32_t __cdecl rts_file_read_int32_10006780(void*, void*);
std::uint32_t __cdecl rts_file_seek_current_10006800(void*, std::int32_t);
}
