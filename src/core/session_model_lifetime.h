#pragma once
#include <cstdint>

namespace nr2003::core {
void __cdecl release_background_models_004346f0();
void __cdecl release_selected_session_model_00432d30();
void __cdecl initialize_session_model_bounds_00433ae0(
    std::uint32_t*,std::uint32_t*,std::uint32_t*,std::uint32_t*,std::uint32_t*,std::uint32_t*,const void*,std::int32_t);
void __cdecl expand_session_model_bounds_004339c0(
    std::uint32_t*,std::uint32_t*,std::uint32_t*,std::uint32_t*,std::uint32_t*,std::uint32_t*,const void*,std::int32_t);
void __fastcall attach_selected_session_model_00578e80(void*,void*,std::uint32_t,void*,const void*);

// Borrowed native views; no storage ownership is added.
extern std::uint8_t selected_collision_parts_0089477c[];
extern std::uint8_t selected_collision_model_00894790[];
}
