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

// Main 00507E80..00507FAE. The 00507820 jump table loads payload+0 for
// both admitted kinds (0x16 and 0x1c); the other cases cannot reach that call.
__attribute__((used)) __declspec(naked) void __cdecl
interpolate_recorded_effect_00507e80(void *) {
  __asm {
        mov edx, [esp + 4]
        mov ecx, [edx + 4]
        movzx eax, word ptr [ecx]
        cmp eax, 0x16
        je interpolate_fraction
        cmp eax, 0x1c
        jne interpolate_done

        fld dword ptr [ecx + 4]
        fcom dword ptr [track_zero_006ea454]
        fnstsw ax
        test ah, 0x41
        jp interpolate_range
        mov eax, [ecx + 8]
        mov dword ptr [recording_configuration_00b8e921 + 5], eax
        jmp clamp_range
    interpolate_range:
    // Load start and end separately, preserving the register operand order
    // before division and multiplication; round only at the output store.
        fld dword ptr [ecx + 0xc]
        fld dword ptr [ecx + 8]
        fsub st(0), st(1)
        fld dword ptr [edx + 8]
        fdiv st(0), st(3)
        fmulp st(1), st(0)
        fadd st(0), st(1)
        fstp dword ptr [recording_configuration_00b8e921 + 5]
        fstp st(0)
    clamp_range:
        lea ecx, [recording_configuration_00b8e921 + 5]
        jmp clamp_interpolation

    interpolate_fraction:
        fld dword ptr [ecx + 4]
        fcom dword ptr [track_zero_006ea454]
        fnstsw ax
        test ah, 0x41
        jp divide_fraction
        mov dword ptr [recording_configuration_00b8e921 + 1], 0x3f800000
        fstp st(0)
        ret
    divide_fraction:
        mov al, byte ptr [ecx + 8]
        fld dword ptr [edx + 8]
        test al, 1
        fdiv st(0), st(1)
        je store_fraction
        fsubr dword ptr [track_one_006e97d8]
    store_fraction:
        fstp dword ptr [recording_configuration_00b8e921 + 1]
        lea ecx, [recording_configuration_00b8e921 + 1]

    clamp_interpolation:
    // FCOM's unordered status follows the interpolation path above and
    // survives both bounds below. Compare the stored binary32, not ST(0).
        fstp st(0)
        fld dword ptr [ecx]
        fcomp dword ptr [track_zero_006ea454]
        fnstsw ax
        test ah, 5
        jp check_upper_bound
        mov dword ptr [ecx], 0
        ret
    check_upper_bound:
        fld dword ptr [ecx]
        fcomp dword ptr [track_one_006e97d8]
        fnstsw ax
        test ax, 0x4100
        jne interpolate_done
        mov dword ptr [ecx], 0x3f800000
    interpolate_done:
        ret
  }
}

__forceinline volatile std::uint32_t& replay_word(std::uintptr_t address) {
    return recording_word(reinterpret_cast<void*>(address));
}

__forceinline unsigned short compare_replay_word_with_zero(const volatile std::uint32_t& word) {
    unsigned short status;
    __asm__ volatile("flds %1; fcomps %2; fnstsw %%ax"
                     : "=a"(status) : "m"(word), "m"(track_zero_006ea454) : "st", "memory");
    return status;
}

bool replay_ordered_less(unsigned short status) {
    // C0 is set for less and unordered. C2 is set only for unordered.
    return (status & 0x0500u) == 0x0100u;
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
        auto& elapsed = replay_word(row + 8u);
        // Round at the store to the row, using the caller's x87 control word.
        __asm__ volatile("flds %1; fadds %0; fstps %0"
                         : "+m"(elapsed) : "m"(step) : "st", "memory");

        if (!default_speed_event || seeking == 0) {
            const auto compared_row = recording_word(&state.cursor);
            const auto& compared_elapsed = replay_word(compared_row + 8u);
            if (!replay_ordered_less(compare_replay_word_with_zero(compared_elapsed))) {
                const auto current_descriptor = replay_word(compared_row + 4u);
                const auto kind = recording_half(current_descriptor);
                const auto duration = recorded_effect_duration_00507770(
                    kind, reinterpret_cast<const void*>(current_descriptor + 4u));
                unsigned short status;
                // Compare the duration in ST(0) with the live binary32 word.
                __asm__ volatile("fcomps %2; fnstsw %%ax"
                                 : "=a"(status) : "t"(duration), "m"(compared_elapsed) : "st", "memory");
                if (!replay_ordered_less(status)) {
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
                unsigned short status;
                std::uint8_t flags;
                // Read the flags after FCOMP, before taking the status word.
                __asm__ volatile("flds %2; fcomps %3; movb %4, %1; fnstsw %%ax"
                                 : "=a"(status), "=q"(flags)
                                 : "m"(step), "m"(track_zero_006ea454),
                                   "m"(recording_byte(current_descriptor + 8u)) : "st", "memory");
                const bool positive_step = (status & 0x4100u) == 0;
                const bool invert = (flags & 1u) != 0;
                recording_word(recording_configuration_00b8e921 + 1) =
                    positive_step != invert ? 0x3f800000u : 0u;
                break;
            }
            case 0x1c: {
                const bool positive_step = (compare_replay_word_with_zero(step) & 0x4100u) == 0;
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
                        // Keep the native increment as one memory instruction.
                        __asm__ volatile("incl %0" : "+m"(replay_word(replacement + 4u)) : : "cc", "memory");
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
__declspec(naked) void __cdecl step_replay_forward_00502870(std::int32_t) {
  __asm {
        call notify_recording_observer_00504f30
        mov eax, [default_model_enabled_00b8e59a]
        test eax, eax
        je forward_idle
        dec eax
        jne forward_done
        mov eax, [recording_playback_cursor_00b8e59e]
        mov dword ptr [recording_speed_00b8e5aa], 0
        push eax
        mov byte ptr [recording_reciprocal_00b8e5ae], 0
        mov byte ptr [recording_configuration_00b8e921], 1
        call next_controller_record_00501ea0
        add esp, 4
        test eax, eax
        je forward_advance
        mov ecx, [recording_initial_step_00b715c0]
        push 1
        push ecx
        call update_replay_effects_00507c90
        add esp, 8
    forward_advance:
        mov dword ptr [esp + 4], 1
        jmp advance_controller_playback_00503480
    forward_idle:
        call last_controller_record_00501f20
        test eax, eax
        je forward_done
        fld dword ptr [zero_seek_duration_006f3fc0]
        mov edx, [recording_record_count_00b8e586]
        push ecx
        fstp dword ptr [esp]
        dec edx
        push edx
        call last_controller_record_00501f20
        push eax
        call seek_recording_backward_00502690
        add esp, 0xc
        mov dword ptr [recording_speed_00b8e5aa], 0
    forward_done:
        ret
  }
}

// Main 00502900..00502996. Reverse uses FLD/FCHS/FSTP before calling the
// service.
__declspec(naked) void __cdecl step_replay_reverse_00502900(std::int32_t) {
  __asm {
        call notify_recording_observer_00504f30
        mov eax, [default_model_enabled_00b8e59a]
        test eax, eax
        je reverse_idle
        dec eax
        jne reverse_done
        mov eax, [recording_playback_cursor_00b8e59e]
        mov dword ptr [recording_speed_00b8e5aa], 0
        push eax
        mov byte ptr [recording_reciprocal_00b8e5ae], 0
        mov byte ptr [recording_configuration_00b8e921], 1
        call previous_record_00501ee0
        add esp, 4
        test eax, eax
        je reverse_advance
        fld dword ptr [recording_initial_step_00b715c0]
        push 1
        push ecx
        fchs
        fstp dword ptr [esp]
        call update_replay_effects_00507c90
        add esp, 8
    reverse_advance:
        mov dword ptr [esp + 4], -1
        jmp advance_controller_playback_00503480
    reverse_idle:
        call last_controller_record_00501f20
        test eax, eax
        je reverse_done
        fld dword ptr [zero_seek_duration_006f3fc0]
        push ecx
        mov ecx, [recording_record_count_00b8e586]
        fstp dword ptr [esp]
        dec ecx
        push ecx
        call last_controller_record_00501f20
        push eax
        call seek_recording_backward_00502690
        add esp, 0xc
        mov dword ptr [recording_speed_00b8e5aa], 0
    reverse_done:
        ret
  }
}
} // namespace nr2003::network
