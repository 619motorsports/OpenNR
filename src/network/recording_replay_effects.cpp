#ifndef NR2003_EXTENDED_X87
#error This unit requires the extended x87 compiler rule.
#endif
#include "recording_replay_effects.h"
#include "physics/pit_lane_query.h"
#include "physics/track_coordinates.h"
#include "recording_events.h"
#include "recording_lifecycle.h"
#include "session_transition.h"

static_assert(sizeof(void *) == 4 && __LDBL_MANT_DIG__ == 64);

namespace nr2003::network {

// Clang's assembler needs complete types for these existing packed data views.
extern std::uint8_t recording_configuration_00b8e921[0x19];
extern std::uint8_t recording_speed_00b8e5aa[4];
extern std::uint8_t recording_reciprocal_00b8e5ae[1];
extern std::uint8_t recording_playback_cursor_00b8e59e[4];
extern std::uint8_t recording_initial_step_00b715c0[4];
extern std::uint8_t recording_record_count_00b8e586[4];

namespace {
using nr::physics::default_model_enabled_00b8e59a;
using nr::physics::track_one_006e97d8;
using nr::physics::track_zero_006ea454;
__attribute__((used)) const float zero_seek_duration_006f3fc0 = 0.0f;

__forceinline volatile std::uint32_t& replay_word(std::uintptr_t address) {
    return recording_word(reinterpret_cast<void*>(address));
}

__forceinline float read_replay_float(std::uintptr_t address) {
    return __builtin_bit_cast(float, static_cast<std::uint32_t>(replay_word(address)));
}

__forceinline void write_replay_float(std::uintptr_t address, float value) {
    replay_word(address) = __builtin_bit_cast(std::uint32_t, value);
}

__forceinline void clamp_replay_unit(std::uintptr_t address) {
    const float value = read_replay_float(address);
    if (value < track_zero_006ea454) {
        replay_word(address) = 0u;
    } else if (value > track_one_006e97d8) {
        replay_word(address) = 0x3f800000u;
    }
}

// Main 00507E80..00507FAE. The 00507820 jump table loads payload+0 for
// both admitted kinds (0x16 and 0x1c); the other cases cannot reach that call.
__attribute__((used)) void __cdecl interpolate_recorded_effect_00507e80(void *row_ptr) {
    const auto row = reinterpret_cast<std::uintptr_t>(row_ptr);
    const auto descriptor = replay_word(row + 4u);
    const auto kind = recording_half(descriptor);
    if (kind == 0x1cu) {
        const auto output = reinterpret_cast<std::uintptr_t>(recording_configuration_00b8e921 + 5);
        const float duration = read_replay_float(descriptor + 4u);
        if (duration <= track_zero_006ea454) {
            replay_word(output) = replay_word(descriptor + 8u);
        } else {
            const float start = read_replay_float(descriptor + 0xcu);
            const float end = read_replay_float(descriptor + 8u);
            const float elapsed = read_replay_float(row + 8u);
            const long double result =
                (static_cast<long double>(end) - start) *
                (static_cast<long double>(elapsed) / duration) +
                start;
            write_replay_float(output, static_cast<float>(result));
        }
        clamp_replay_unit(output);
    } else if (kind == 0x16u) {
        const auto output = reinterpret_cast<std::uintptr_t>(recording_configuration_00b8e921 + 1);
        const float duration = read_replay_float(descriptor + 4u);
        if (duration <= track_zero_006ea454) {
            replay_word(output) = 0x3f800000u;
            return;
        }
        const auto flags = recording_byte(descriptor + 8u);
        const float elapsed = read_replay_float(row + 8u);
        long double fraction = static_cast<long double>(elapsed) / duration;
        if ((flags & 1u) != 0) {
            fraction = static_cast<long double>(track_one_006e97d8) - fraction;
        }
        write_replay_float(output, static_cast<float>(fraction));
        clamp_replay_unit(output);
    }
}
} // namespace

// Main 00507C90..00507E71. Read the caller's step word and seeking byte
// from their stack slots when needed. A provider can change either value.
__declspec(noinline) void __cdecl update_replay_effects_00507c90(std::uint32_t, std::uint8_t) {
    const auto homes = reinterpret_cast<std::uintptr_t>(__builtin_frame_address(0)) + 8u;
    const auto& step = replay_word(homes);
    const auto& seeking = recording_byte(homes + 4u);
    struct {
        std::uint32_t cursor;
        void* temporary_holder;
    } state;
    recording_word(&state.cursor) = 0;

    while (next_recorded_effect_00508050(&state.cursor) != 0) {
        const auto row = recording_word(&state.cursor);
        const auto descriptor = replay_word(row + 4u);
        const bool default_speed_event =
            recording_half(descriptor) == 0x19u && (recording_byte(descriptor + 8u) & 0xfeu) == 0;
        const float step_value = __builtin_bit_cast(float, static_cast<std::uint32_t>(step));
        const float updated_elapsed =
            static_cast<float>(static_cast<long double>(step_value) + read_replay_float(row + 8u));
        write_replay_float(row + 8u, updated_elapsed);

        if (!default_speed_event || seeking == 0) {
            const auto compared_row = recording_word(&state.cursor);
            const float compared_elapsed = read_replay_float(compared_row + 8u);
            if (!(compared_elapsed < track_zero_006ea454)) {
                const auto current_descriptor = replay_word(compared_row + 4u);
                const auto kind = recording_half(current_descriptor);
                const auto duration = recorded_effect_duration_00507770(
                    kind, reinterpret_cast<const void*>(current_descriptor + 4u));
                if (!(duration < compared_elapsed)) {
                    interpolate_recorded_effect_00507e80(
                        reinterpret_cast<void*>(recording_word(&state.cursor)));
                    continue;
                }
            }
        }

        if (default_speed_event && seeking == 0) {
            if (recording_word(recording_speed_00b8e5aa) == 0 &&
                recording_byte(reinterpret_cast<std::uintptr_t>(recording_reciprocal_00b8e5ae)) == 0 &&
                recording_word(&default_model_enabled_00b8e59a) == 1) {
                change_recording_playback_005024a0(0.0f, 1, 1);
                recording_word(recording_configuration_00b8e921 + 0x11) = 1;
                recording_byte(reinterpret_cast<std::uintptr_t>(recording_configuration_00b8e921 + 0x15)) = 0;
            }
        } else {
            const auto completion_row = recording_word(&state.cursor);
            const auto current_descriptor = replay_word(completion_row + 4u);
            switch (recording_half(current_descriptor)) {
            case 0x16: {
                const bool positive_step =
                    __builtin_bit_cast(float, static_cast<std::uint32_t>(step)) > track_zero_006ea454;
                const bool invert = (recording_byte(current_descriptor + 8u) & 1u) != 0;
                recording_word(recording_configuration_00b8e921 + 1) =
                    positive_step != invert ? 0x3f800000u : 0u;
                break;
            }
            case 0x1c: {
                const bool positive_step =
                    __builtin_bit_cast(float, static_cast<std::uint32_t>(step)) > track_zero_006ea454;
                const auto endpoint = replay_word(current_descriptor + (positive_step ? 8u : 0xcu));
                recording_word(recording_configuration_00b8e921 + 5) = endpoint;
                break;
            }
            case 0x14: {
                const auto source = clear_session_object_holder_004ed0c0(&state.temporary_holder);
                const auto holder_row = recording_word(&state.cursor);
                auto replacement = replay_word(source);
                auto& holder = replay_word(holder_row + 0xcu);
                const auto previous = holder;
                if (previous != replacement) {
                    if (previous != 0) {
                        auto& refs = replay_word(previous + 4u);
                        const auto remaining = refs - 1u;
                        refs = remaining;
                        if (remaining == 0) {
                            const auto table = replay_word(previous);
                            const auto destroy = replay_word(table);
                            reinterpret_cast<void (__thiscall*)(void*, std::uint32_t)>(destroy)(
                                reinterpret_cast<void*>(previous), 1);
                        }
                    }
                    replacement = replay_word(source);
                    holder = replacement;
                    if (replacement != 0) {
                        auto& refs = replay_word(replacement + 4u);
                        refs = refs + 1u;
                    }
                }
                // The rebuilt fastcall takes the native live EAX value in EDX.
                release_session_object_holder_004ed160(&state.temporary_holder, replacement);
                break;
            }
            }
        }

        // Reload the cursor between stores. The first store can alias it.
        replay_word(recording_word(&state.cursor)) = 0;
        replay_word(recording_word(&state.cursor) + 4u) = 0;
    }
}

// Main 00502870..005028FD. Forward passes the interval as a raw word.
void __cdecl step_replay_forward_00502870(std::int32_t) {
    notify_recording_observer_00504f30();
    const auto enabled = recording_word(&default_model_enabled_00b8e59a);
    if (enabled == 0) {
        if (last_controller_record_00501f20() == 0) return;
        const auto index = recording_word(recording_record_count_00b8e586) - 1u;
        const auto record = last_controller_record_00501f20();
        seek_recording_backward_00502690(record, index, zero_seek_duration_006f3fc0);
        recording_word(recording_speed_00b8e5aa) = 0;
        return;
    }
    if (enabled != 1) return;
    const auto cursor = recording_word(recording_playback_cursor_00b8e59e);
    recording_word(recording_speed_00b8e5aa) = 0;
    recording_byte(reinterpret_cast<std::uintptr_t>(recording_reciprocal_00b8e5ae)) = 0;
    recording_byte(reinterpret_cast<std::uintptr_t>(recording_configuration_00b8e921)) = 1;
    if (next_controller_record_00501ea0(cursor) != 0) {
        update_replay_effects_00507c90(recording_word(recording_initial_step_00b715c0), 1);
    }
    advance_controller_playback_00503480(1);
}

// Main 00502900..00502996. Reverse negates the initial step before calling the service.
void __cdecl step_replay_reverse_00502900(std::int32_t) {
    notify_recording_observer_00504f30();
    const auto enabled = recording_word(&default_model_enabled_00b8e59a);
    if (enabled == 0) {
        if (last_controller_record_00501f20() == 0) return;
        const auto index = recording_word(recording_record_count_00b8e586) - 1u;
        const auto record = last_controller_record_00501f20();
        seek_recording_backward_00502690(record, index, zero_seek_duration_006f3fc0);
        recording_word(recording_speed_00b8e5aa) = 0;
        return;
    }
    if (enabled != 1) return;
    const auto cursor = recording_word(recording_playback_cursor_00b8e59e);
    recording_word(recording_speed_00b8e5aa) = 0;
    recording_byte(reinterpret_cast<std::uintptr_t>(recording_reciprocal_00b8e5ae)) = 0;
    recording_byte(reinterpret_cast<std::uintptr_t>(recording_configuration_00b8e921)) = 1;
    if (previous_record_00501ee0(cursor) != 0) {
        const float initial_step = __builtin_bit_cast(
            float, static_cast<std::uint32_t>(recording_word(recording_initial_step_00b715c0)));
        const float negated = -initial_step;
        update_replay_effects_00507c90(__builtin_bit_cast(std::uint32_t, negated), 1);
    }
    advance_controller_playback_00503480(-1);
}
} // namespace nr2003::network
