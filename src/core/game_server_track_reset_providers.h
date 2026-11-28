#pragma once
#include "game_server_track_reset.h"
#include "game_server_track_response.h"
#include "task_clock_math.h"
#include "../network/context_protocol.h"
#include "../menus/audio_root.h"
#include "../physics/track_initialization.h"
#include "../physics/track_coordinates.h"
#include "../physics/track_edges.h"

namespace nr2003::core {
template<class T> inline volatile T& track_reset_field(const void* object, std::uint32_t offset) {
    return server_packet_field<T>(static_cast<std::uint8_t*>(const_cast<void*>(object)), offset);
}
std::uint8_t __cdecl track_reset_supported_005a1fd0(void*);
std::uint8_t __cdecl track_reset_ratio_valid_005a1fe0(void*);
std::uint32_t __cdecl track_reset_frame_mode_005a1f00(void*);
std::uint32_t __cdecl track_reset_frame_aligned_005a1f40(void*);
std::uint32_t __cdecl quantize_track_reset_position_00516dfa(float);
std::int32_t __cdecl pack_track_reset_value_005beac0(const void*, float);
// Native receiver declaration, without a model layout or instance.
struct TrackResetModelPredicate { std::uint32_t __thiscall flags_0052e210(); };
extern const std::uint8_t track_reset_literal_006f6f14[];
extern const std::uint8_t track_reset_literal_006f6f18[];
extern const std::uint8_t track_reset_literal_006f6f0c[];
extern const std::uint8_t track_reset_literal_006f49dc[];
extern const std::uint8_t track_reset_literal_006f6f1c[];
extern const std::uint8_t controller_step_constant_006ee598[];
// Shared descriptor initialization and scale writers remain outside this batch.
extern std::uint8_t track_reset_descriptor_00e0b640[];
extern std::uint8_t track_reset_descriptor_00e0b65c[];
extern std::uint8_t track_reset_descriptor_00e0b68c[];
extern std::uint8_t track_reset_descriptor_00e0b6a4[];
extern std::uint8_t track_reset_descriptor_00e0b6c0[];
extern std::uint8_t track_reset_descriptor_00e0b6dc[];
extern std::uint8_t track_reset_descriptor_00e0b704[];
extern std::uint8_t track_reset_scale_00e0b6bc[];
extern std::uint8_t track_reset_scale_00e0b6f4[];
}
