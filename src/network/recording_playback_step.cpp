#include "recording_playback_step.h"
#include "recording_playback_results.h"
#include "recording_ambient.h"
#include "recording_effect_queue.h"
#include "recording_lifecycle.h"
#include "recording_replay_effects.h"
#include "socket_service.h"
#include "core/game_background.h"
#include "core/game_server_session_step.h"
#include "core/game_server_track_updates.h"
#include "physics/pit_lane_query.h"
#include <intrin.h>

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];
void __fastcall update_replay_view_005697e0(void*);
}

namespace nr2003::network {
void __cdecl seek_replay_incident_forward_00504f40();
void __cdecl seek_replay_incident_backward_00504f60();

namespace playback_step_detail {
void* pointer(std::uint32_t p) { return reinterpret_cast<void*>(p); }
volatile std::uint32_t& word(std::uint32_t p, std::uint32_t offset = 0) {
    return recording_word(pointer(p + offset));
}
std::uint32_t linked(std::uint32_t p) { return p == 0 ? 0 : p - 4u; }
void publish_time(std::uint32_t slot_offset) {
    const auto object = recording_word(recording_session_00c72160);
    const auto table = word(object);
    __asm { call recorded_result_cutoff_005aa840
        mov ecx, dword ptr [recording_session_00c72160]
        sub esp, 8
        fstp qword ptr [esp]
        mov esi, table
        mov edx, slot_offset
        call dword ptr [esi+edx] }
}
void order_models() {
    const auto first = recording_word(recording_model_head_00e4d4b8);
    auto minimum = first;
    const auto initial_state = word(first, 0x5ae);
    __asm { mov eax, initial_state
        fld dword ptr [eax+3ch] }
    auto current = linked(word(first, 4));
    do {
        const auto state = word(current, 0x5ae);
        std::uint16_t status;
        __asm { mov edx, state
            fcom dword ptr [edx+3ch]
            fnstsw ax
            mov status, ax }
        if ((status & 0x4100u) == 0) {
            __asm { fstp st(0)
                mov edx, state
                fld dword ptr [edx+3ch] }
            minimum = current;
        }
        current = linked(word(current, 4));
    } while (current != first);
    recording_word(recording_model_head_00e4d4b8) = minimum;
    const auto next = linked(word(minimum, 4));
    __asm fstp st(0)
    current = linked(word(next, 4));
    if (current == minimum) return;
    do {
        const auto model = current;
        const auto model_link = model + 4u;
        current = linked(word(model, 4));
        for (;;) {
            auto previous_link = word(model, 8);
            const auto previous = linked(previous_link);
            const auto previous_state = word(previous, 0x5ae);
            const auto state = word(model, 0x5ae);
            std::uint16_t status;
            __asm { mov edx, previous_state
                mov ecx, state
                fld dword ptr [edx+3ch]
                fcomp dword ptr [ecx+3ch]
                fnstsw ax
                mov status, ax }
            if ((status & 0x4100u) != 0) break;
            const auto following = linked(word(model_link));
            previous_link = linked(previous_link);
            const auto before = linked(word(previous_link, 8));
            const auto previous_field = previous_link + 4u;
            word(following, 8) = previous_field;
            word(model_link) = previous_field;
            word(model, 8) = before == 0 ? 0 : before + 4u;
            word(previous_field) = following + 4u;
            word(previous_link, 8) = model_link;
            word(before, 4) = model_link;
        }
    } while (current != recording_word(recording_model_head_00e4d4b8));
}
}
// NR2003.exe 00503700, 646 bytes. Iteration reuses the caller's original direction word.
void __cdecl update_recorded_models_00503700(std::int32_t direction) {
    using namespace playback_step_detail;
    auto** cursor = static_cast<void**>(_AddressOfReturnAddress()) + 1;
    adjust_recorded_time_005aa790(direction);
    const auto tick = recording_word(recording_tick_00e56d20);
    for (std::uint32_t index = 0; index != 48; ++index) {
        auto* auxiliary = reinterpret_cast<core::ServerStepAuxiliary*>(recording_auxiliary_00e4d4c8 + index * 0x32cu);
        auxiliary->advance_005a0b60(tick, recording_word(recording_step_00e4d4c0));
    }
    update_ambient_voices_00593510(1);
    if (recording_word(recording_session_00c72160) != 0) {
        publish_time(0xb8);
        publish_time(0xc0);
    }
    update_scene_effects_005ae660();
    recording_word(cursor) = 0;
    while (next_active_recorded_model_005aa650(cursor)) {
        auto model = recording_word(cursor);
        const auto index = word(model, 0x5b2);
        auto* auxiliary = reinterpret_cast<core::ServerStepAuxiliary*>(recording_auxiliary_00e4d4c8 + index * 0x32cu);
        std::uint8_t* state;
        if (auxiliary->query_state_005a13f0(&state) != 0) {
            model = recording_word(cursor);
            word(model, 0x5ae) = reinterpret_cast<std::uintptr_t>(state);
            if (word(model, 4) == 0) {
                activate_recorded_model_005aa460(pointer(model));
                model = recording_word(cursor);
            }
            update_recorded_model_render_005637e0(pointer(model), 1);
        } else {
            model = recording_word(cursor);
            if (word(model, 4) != 0) {
                unlink_recorded_model_005aa570(pointer(model));
                model = recording_word(cursor);
            }
            word(model, 0x5ae) = 0;
        }
    }
    if (static_cast<std::int32_t>(recording_word(recording_model_count_00e4d4bc)) > 1) order_models();
    const auto countdown = recording_word(recording_reset_words_00e56d08 + 0x1c) - 1u;
    recording_word(recording_reset_words_00e56d08 + 0x1c) = countdown;
    if (static_cast<std::int32_t>(countdown) <= 0) {
        update_recorded_results_00503990();
        recording_word(recording_reset_words_00e56d08 + 0x1c) = static_cast<std::uint32_t>(task_rate_005f7c50()) * 6u;
    }
}
}

namespace nr2003::network {
namespace {
constexpr auto* replay_reciprocal_countdown =
    core::main_zero_state_00761000 + (0x00b8e5afu - 0x00761000u);

bool prepare_replay_boundary_seek() {
    notify_recording_observer_00504f30();
    const auto active = recording_word(&nr::physics::default_model_enabled_00b8e59a);
    if (active == 0) return true;
    if (active != 1) return false;

    auto& tail = static_cast<volatile std::uint8_t&>(recording_marker_cursor_00b8e5b5[3]);
    auto& head = recording_word(recording_marker_skipped_00b8e5b4);
    const auto saved_tail = tail;
    const auto saved_head = head;
    set_recording_mode_00502b50(1);
    head = saved_head;
    tail = saved_tail;
    return true;
}

// Main 00502C20..00502C74 and 00502C80..00502CF3 ignore their caller's word.
__declspec(noinline) void __cdecl seek_replay_start_00502c20(std::uint32_t) {
    if (!prepare_replay_boundary_seek()) return;
    set_recording_position_00501f70(recording_word(recording_oldest_00b70dbc), 0, 0);
    recording_word(recording_speed_00b8e5aa) = 0;
}

__declspec(noinline) void __cdecl seek_replay_end_00502c80(std::uint32_t) {
    if (!prepare_replay_boundary_seek() || last_controller_record_00501f20() == 0) return;
    const auto index = recording_word(recording_record_count_00b8e586) - 1u;
    const auto record = last_controller_record_00501f20();
    seek_recording_backward_00502690(record, index, 1.0f);
    while (advance_controller_playback_00503480(1)) {}
    recording_word(recording_speed_00b8e5aa) = 0;
}

// Main 00504EF0..00504F20. Observe callback changes on the same receiver.
struct ReplayTickObserver {
    __declspec(noinline) void __thiscall service_00504ef0() {
        const auto receiver = reinterpret_cast<std::uintptr_t>(this);
        const auto mode = recording_word(reinterpret_cast<void*>(receiver + 4u));
        if (mode == 1 || mode == 2) dispatch((mode - 1u) * 4u);
        if (recording_word(reinterpret_cast<void*>(receiver + 4u)) != 0 &&
            recording_word(reinterpret_cast<void*>(receiver + 8u)) == 0)
            dispatch(8);
    }

private:
    __forceinline void dispatch(std::uint32_t offset) {
        const auto table = recording_word(this);
        const auto entry = recording_word(reinterpret_cast<void*>(table + offset));
        reinterpret_cast<void (__thiscall*)(ReplayTickObserver*)>(entry)(this);
    }
};

__forceinline std::uint32_t speed_magnitude(std::uint32_t speed) {
    return (speed & 0x80000000u) != 0 ? 0u - speed : speed;
}

__forceinline std::uint32_t reverse_effect_step_bits() {
    std::uint32_t bits;
    __asm {
        fld dword ptr [recording_initial_step_00b715c0]
        fchs
        fstp dword ptr [bits]
    }
    return bits;
}

__forceinline std::uint32_t replay_view_rate_bits() {
    auto* const ratio = recording_configuration_00b8e921 + 5u; // 00B8E926
    std::uint32_t bits;
    __asm {
        mov eax, ratio
        fld dword ptr [eax]
        fmul dword ptr [eax]
        fmul dword ptr [eax]
        fstp dword ptr [bits]
    }
    return bits;
}
}

// Main 00503C00..00503D5E. Sample inputs in order and handle only the first hit.
__declspec(noinline) void __cdecl pump_recording_controls_00503c00() {
    const auto phase = core::game_background_phase_0055a5a0();
    if (phase != 4 && phase != 1 && phase != 5) return;

    const auto pressed = [](std::uint32_t slot) {
        return static_cast<std::uint8_t>(core::session_input_active_0057af40(slot)) != 0;
    };
    if (pressed(0x5a)) return seek_replay_start_00502c20(1);
    if (pressed(0x5b)) return seek_replay_incident_backward_00504f60();
    if (pressed(0x5c)) return seek_previous_replay_lap_00502d50(1);
    if (pressed(0x5d)) return accelerate_replay_reverse_00502ad0();
    if (pressed(0x5e)) return step_replay_reverse_00502900(1);
    if (pressed(0x5f)) return change_recording_playback_005024a0(0.0f, 1, 1);
    if (pressed(0x60)) return set_recording_mode_00502b50(1);
    if (pressed(0x61)) return slow_replay_005029a0();
    if (pressed(0x62)) return step_replay_forward_00502870(1);
    if (pressed(0x63)) return accelerate_replay_forward_00502a50();
    if (pressed(0x64)) return seek_next_replay_lap_00502d00(1);
    if (pressed(0x65)) return seek_replay_incident_forward_00504f40();
    if (pressed(0x66)) seek_replay_end_00502c80(1);
}
}

namespace nr2003::core {
// Main 00503A80..00503BF6. The control pump runs before the active-state read.
__declspec(noinline) void __cdecl advance_recording_tick_00503a80() {
    using namespace network;
    if (static_cast<volatile std::uint8_t&>(nr::physics::default_model_ready_00b8f15c) == 0)
        return;
    pump_recording_controls_00503c00();

    if (recording_word(&nr::physics::default_model_enabled_00b8e59a) == 1) {
        auto& speed = recording_word(recording_speed_00b8e5aa);
        auto& configuration = static_cast<volatile std::uint8_t&>(recording_configuration_00b8e921[0]);
        const auto direction = static_cast<std::int32_t>(speed);
        if (direction != 0) {
            const auto step = direction < 0 ? reverse_effect_step_bits() :
                recording_word(recording_initial_step_00b715c0);
            configuration = 0;
            update_replay_effects_00507c90(step, 0);
        } else {
            std::uint32_t effect = 0;
            if (find_recorded_effect_kind_00507b90(&effect, 0x19) != 0) {
                const auto descriptor = recording_word(reinterpret_cast<void*>(effect + 4u));
                if ((recording_byte(descriptor + 8u) & 0xfeu) == 0 && configuration == 0)
                    update_replay_effects_00507c90(recording_word(recording_initial_step_00b715c0), 0);
            }
        }

        auto& countdown = recording_word(recording_countdown_00b8e5a6);
        auto& reciprocal = static_cast<volatile std::uint8_t&>(recording_reciprocal_00b8e5ae[0]);
        const auto next_countdown = countdown - 1u;
        const bool use_reciprocal = reciprocal != 0;
        countdown = next_countdown;
        bool advance_failed = false;
        if (use_reciprocal) {
            auto& remaining = recording_word(replay_reciprocal_countdown);
            const auto next = remaining - 1u;
            remaining = next;
            if ((next & 0x80000000u) != 0) {
                if (!advance_controller_playback_00503480(static_cast<std::int32_t>(speed))) {
                    speed = 0;
                    reciprocal = 0;
                }
                remaining = speed_magnitude(speed);
            }
        } else {
            for (auto steps = speed_magnitude(speed);
                 steps != 0 && recording_word(recording_playback_cursor_00b8e59e) != 0;
                 --steps) {
                if (advance_controller_playback_00503480(static_cast<std::int32_t>(speed))) continue;
                speed = 0;
                advance_failed = true;
                break;
            }
        }

        const auto running = !advance_failed && speed == 1 && reciprocal == 0;
        auto* const transition = recording_transition_00503470();
        transition->set_replay_rate_00569270(running ? replay_view_rate_bits() : 0u);
        update_replay_view_005697e0(transition);
        if (speed == 0) update_recording_deadline_005036a0();
    }

    const auto observer = recording_word(recording_observer_00b8e91d);
    if (observer != 0) reinterpret_cast<ReplayTickObserver*>(observer)->service_00504ef0();
}
}

#pragma optimize("", on)
#pragma runtime_checks("", restore)
