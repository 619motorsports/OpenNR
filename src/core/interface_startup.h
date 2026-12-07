#pragma once
#include "../platform/ptr32.h"
#include <cstdint>
#include "core/game_main.h"
#include "core/game_server_session_transition.h"
#include "core/game_server_session_step.h"
#include "core/game_server_track_geometry.h"
#include "core/short_model_reset.h"
#include "physics/model_wear.h"
#include "physics/track_coordinates.h"

namespace nr2003::core {
extern std::uint8_t startup_model_0076f620[0x29456];
extern std::uint8_t startup_session_007a7ef0[];
extern std::uint8_t startup_simulation_007a6e28[];
extern std::uint8_t startup_records_007bf3f0[];
extern std::uint8_t startup_interface_0076b140[];
extern std::uint8_t startup_background_0079c5b8[];
extern std::uint8_t startup_interface_0086be30[];
extern std::uint8_t startup_interface_007a6998[];
extern std::uint8_t startup_interface_0086be08[];
extern std::uint8_t startup_pairs_0086be00[];
extern std::uint8_t startup_pairs_0079c5b0[];
extern std::uint8_t startup_named_0086bd98[];
extern std::uint8_t startup_named_007a6db0[];
extern std::uint8_t startup_interface_007a68f8[];
extern std::uint8_t startup_pair_source_007a67c0[];
extern std::uint8_t startup_pair_source_007a6c60[];
extern std::uint8_t startup_named_source_00798a78[0x3B36];
extern std::uint8_t startup_named_source_007be430[];
extern std::uint8_t startup_interface_slot_00be0e38[];
extern std::uint8_t startup_interface_slot_00be0e3c[];
extern std::uint8_t startup_interface_slot_00be0e44[];
extern std::uint8_t startup_interface_slot_00be0e48[];
extern std::uint8_t startup_interface_slot_00be0e4c[];
extern std::uint8_t startup_interface_slot_00be0e50[];
extern std::uint8_t startup_interface_slot_00be0e54[];
extern std::uint8_t startup_interface_slot_00be0e5c[];
extern std::uint8_t startup_interface_slot_00be0e60[];
extern float startup_scalar_0074c6ec;
extern float startup_scalar_0074c6f0;
extern std::uint32_t published_interface_session_0074c6f8;
extern std::uint8_t startup_flag_object_00871358[];

struct StartupModelFields {
    __declspec(noinline) std::uint32_t __thiscall initialize_0053a460();
};
struct StartupFlagFields {
    __declspec(noinline) std::uint32_t __thiscall bind_00534950(std::uint32_t);
    __declspec(noinline) std::uint32_t __thiscall clear_005349c0();
};
__declspec(noinline) void __cdecl publish_interfaces_005389d0(
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
void __cdecl end_00538aa0();
void __cdecl reset_background_interfaces_005390e0();
void __cdecl begin_background_interfaces_00539180();
void __cdecl finalize_background_interfaces_00539230();

inline volatile std::uint32_t& startup_word(void* address) {
    return *reinterpret_cast<volatile std::uint32_t*>(address);
}
inline std::uint32_t startup_address(const void* address) {
    return nr::platform::ptr_to_u32(address);
}
}
