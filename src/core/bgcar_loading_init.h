#pragma once
#include <cstdint>

class PersistentObject;

namespace nr2003::core {
using BgCarLoadingFactory = ::PersistentObject* (__cdecl*)();
extern std::uint8_t bgcar_loading_info_00ee1058[];
extern const char bgcar_descriptor_name_00752f24[];
::PersistentObject* __cdecl create_bgcar_descriptor_005bede0();
void** __cdecl loading_info_head_005cfcea();
__declspec(noinline) void** __cdecl initialize_bgcar_loading_005beec0();
void** __cdecl begin_bgcar_loading_005beeb0();
}
