#include "recording_playback_step.h"
#include "recording_playback_results.h"
#include "recording_ambient.h"
#include "recording_effect_queue.h"
#include "socket_service.h"
#include "core/game_server_session_step.h"
#include <intrin.h>

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::network {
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
#pragma optimize("", on)
#pragma runtime_checks("", restore)
