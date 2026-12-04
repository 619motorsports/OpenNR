#pragma once
#include <cstdint>

namespace nr::physics {
void* __cdecl acquire_track_model_resource_00525960(std::uint32_t, std::uint32_t, std::uint32_t);
void* __cdecl track_model_time_or_action_005259e0(std::uint32_t, std::int32_t, std::uint32_t);
void* __cdecl track_model_paint_00525a40(std::uint32_t, std::uint32_t);
void* __cdecl shared_track_model_resource_00525a70();
}

namespace nr2003::server {
void* __cdecl track_model_time_or_action_005254f0(std::uint32_t, std::int32_t, std::uint32_t);
void* __cdecl track_model_paint_00525550(std::uint32_t, std::uint32_t);
void* __cdecl shared_track_model_resource_00525580();
}
