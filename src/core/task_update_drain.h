#pragma once
#include "../platform/msvc_alias.h"

#include "task_state_exchange.h"
#include "../network/rts_ring.h"

namespace nr2003::core {
using TaskUpdateCallback = void (__cdecl*)(std::uint32_t, std::uint32_t);
extern std::uint32_t task_update_storage_00f726b0[33];
extern network::RtsRingDescriptor task_update_queue_00f72734;
extern TaskUpdateCallback volatile task_update_callback_00f72748;
extern char task_update_source_00755ce4[49];
extern char task_update_overflow_00755d18[26];
extern char task_update_source_00755d34[49];
extern char task_update_cookie_00755d68[15];
NR_ASSERT_LAYOUT_32((sizeof(task_update_storage_00f726b0) == 132), "");
NR_ASSERT_LAYOUT_32((sizeof(TaskUpdateCallback) == 4), "");

void __cdecl initialize_game_task_updates_0056f380();
void __cdecl set_task_state_wait_limit_005f8d10(std::int32_t);
void __cdecl initialize_task_updates_005f8d40(TaskUpdateCallback);
void __cdecl set_task_update_callback_005f8d70(TaskUpdateCallback);
void __cdecl detach_task_update_callback_005f8d80();
bool __cdecl task_update_available_005f8da0(std::uint8_t*);
void __cdecl initialize_task_update_request_005f8df0(std::uint8_t*, std::uint32_t, std::uint32_t);
void __cdecl submit_task_update_005f8e20(std::uint8_t*);
std::int32_t __cdecl publish_braking_help_00571040(std::uint8_t);
std::int32_t __cdecl publish_traction_help_00571070(std::uint8_t);
std::int32_t __cdecl publish_stability_control_005710a0(std::uint8_t);
std::int32_t __cdecl publish_steering_assist_005710d0(std::int32_t);
std::uint32_t __cdecl task_update_complete_005f8e80(std::uint8_t*);
void __cdecl drain_task_updates_005f8ec0();
void __cdecl dispatch_task_update_005f8f00(std::uint8_t*);
}
