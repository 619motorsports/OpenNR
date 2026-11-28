#if !defined(NR2003_EXTENDED_X87)
#error This unit requires the extended x87 compiler rule.
#endif
#include "recording_playback.h"
#include "recording_playback_reset.h"
#include "recording_lifecycle.h"
#include "recording_handler_startup.h"
#include "core/crt_startup.h"
#include "core/game_server_track_initialize.h"
#include "core/game_server_track_extended.h"
#include "core/vehicle_state_startup.h"
#include "menus/menu_voice_lifecycle.h"
#include "socket_service.h"
#include "physics/pit_lane_query.h"
#include "physics/track_coordinates.h"
#include <atomic>

#pragma STDC FENV_ACCESS ON
static_assert(__LDBL_MANT_DIG__ == 64 && __LDBL_MAX_EXP__ == 16384, "x87 extended format required");

namespace nr2003::network {
extern "C" {
__declspec(dllimport) extern void (__cdecl* volatile clrDebugWin)();
__declspec(dllimport) extern void (__cdecl* volatile XYdprintf)(std::uint32_t, std::uint32_t, const char*, ...);
}

// NR2003.exe 005ACFE0..005AD029. RTS exports both callback slots as data.
__declspec(noinline) void __cdecl recording_callback_005acfe0(std::uint32_t, std::uint32_t, void*, std::uint32_t) {
    auto* const homes = reinterpret_cast<const char* const volatile*>(
        static_cast<const unsigned char*>(__builtin_frame_address(0)) + 8);
    auto& clear = recording_byte(reinterpret_cast<std::uintptr_t>(recording_descriptor_00e73430) + 0x70u);
    auto& row = recording_word(recording_descriptor_00e73430 + 0x6cu);
    if (clear != 0) {
        clrDebugWin();
        clear = 0;
    }
    const auto* text = homes[2];
    const auto index = row;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    const auto print = XYdprintf;
    print(0, index, text);
    const auto next = row + 1u;
    row = next;
    if (static_cast<std::int32_t>(next) > 23)
        row = 0;
}

extern std::uint8_t recording_sound_pool_00bf8d68[];

namespace {
constexpr std::uint32_t stationary_velocity_006f5a98[3]{};

// Main 005573F0: this exit callback only returns.
void __cdecl finish_recorded_sound_pool_005573f0() {}

// Main 00557530..0055755C. Retire the node before returning it to the free list.
void __cdecl release_recorded_sound_00557530(void* node) {
    const auto address = reinterpret_cast<std::uintptr_t>(node);
    const auto finish = recording_word(reinterpret_cast<void*>(address + 0x58u));
    if (finish != 0)
        reinterpret_cast<void (__cdecl*)()>(finish)();
    recording_word(node) = recording_word(recording_sound_pool_00bf8d68);
    recording_word(recording_sound_pool_00bf8d68) = address;
}
}

// Main 00557480..00557523. The position argument also holds the temporary voice.
__declspec(noinline) std::uint32_t __cdecl play_recorded_sound_00557480(
    std::uint32_t, const void*, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    const auto slot = recording_word(recording_sound_pool_00bf8d68);
    if (slot == 0)
        return 0;
    recording_word(recording_sound_pool_00bf8d68) = recording_word(reinterpret_cast<void*>(slot));
    auto* const homes = reinterpret_cast<std::uint32_t*>(
        static_cast<unsigned char*>(__builtin_frame_address(0)) + 8);
    auto* const node = reinterpret_cast<void*>(slot);
    const auto position = recording_word(homes + 1);
    if (position != 0) {
        core::write_track_position_005f58d0(node, reinterpret_cast<const void*>(position));
        core::write_track_velocity_005f59f0(node, stationary_velocity_006f5a98);
    }
    const auto finish = recording_word(homes + 8);
    const auto flags = recording_word(homes + 9);
    recording_word(reinterpret_cast<void*>(slot + 0x58u)) = finish;
    const auto arg6 = recording_word(homes + 5);
    const auto arg5 = recording_word(homes + 4);
    const auto arg4 = recording_word(homes + 3);
    const auto arg3 = recording_word(homes + 2);
    const auto resource = recording_word(homes);
    menus::create_menu_voice_holder_004ed0d0(reinterpret_cast<void**>(homes + 1), nullptr,
        resource, position == 0 ? 0 : slot, arg3, arg4, arg5, arg6, flags,
        reinterpret_cast<std::uintptr_t>(&release_recorded_sound_00557530), slot, 0);
    const auto voice = recording_word(homes + 1);
    if (voice != 0) {
        const auto output = recording_word(homes + 6);
        const auto channel = recording_word(homes + 7);
        recording_word(reinterpret_cast<void*>(voice + 0x34u)) = output;
        const auto current = recording_word(homes + 1);
        recording_word(reinterpret_cast<void*>(current + 0x38u)) = channel;
    }
    release_session_object_holder_004ed160(reinterpret_cast<void**>(homes + 1));
    return voice != 0;
}

// Main 00557380, 00557390..005573D4 and 005573E0..005573EB. Table slot 0071D6F8.
void __cdecl start_recorded_sound_pool_00557380() {
    auto* const pool = recording_sound_pool_00bf8d68;
    auto cursor = reinterpret_cast<std::uintptr_t>(pool) + 0x10u;
    const auto end = cursor + 25u * 0x5cu;
    auto stride = 0x5cu;
    recording_word(pool + 4) = cursor;
    recording_word(pool + 8) = 25u * stride;
    recording_word(pool + 12) = stride;
    do {
        recording_word(reinterpret_cast<void*>(cursor)) = cursor + stride;
        stride = recording_word(pool + 12);
        cursor += stride;
    } while (cursor < end);
    recording_word(reinterpret_cast<void*>(cursor - stride)) = 0;
    recording_word(pool) = recording_word(pool + 4);
    core::register_exit_006c4f40(finish_recorded_sound_pool_005573f0);
}

// Main 00523DE0..00523F78. Copy the frame, then blend the planar pose if requested.
__declspec(noinline) void __cdecl set_recorded_frame_row_00523de0(void* row, const void*, const void*,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    auto* const homes = reinterpret_cast<std::uint32_t*>(
        static_cast<unsigned char*>(__builtin_frame_address(0)) + 8);
    auto* const output = static_cast<std::uint8_t*>(row);
    const auto* state = reinterpret_cast<const std::uint8_t*>(recording_word(homes + 1));
    recording_word(output) = 0;
    if (state == nullptr)
        return;
    const auto* frame = reinterpret_cast<const std::uint8_t*>(recording_word(homes + 2));
    if (frame == nullptr)
        return;
    const auto selector = recording_word(homes + 9);
    const auto mask = 1u << (selector & 31u);
    const auto frame_modes = recording_word(state + 8);
    recording_word(output) = 1;
    if (((frame_modes >> 20) & mask) != 0)
        recording_word(output) = 3;
    if ((recording_word(state + 4) & 0x10000000u) != 0)
        recording_word(output) |= 4u;
    for (unsigned i = 0; i != 12; i += 4)
        recording_word(output + 4 + i) = recording_word(frame + i);
    recording_word(output + 0x10) = recording_word(homes + 3);
    for (unsigned i = 0; i != 12; i += 4)
        recording_word(output + 0x14 + i) = recording_word(frame + 0x24 + i);
    recording_word(output + 0x20) = recording_word(homes + 7);
    recording_word(output + 0x24) = recording_word(homes + 8);
    const auto low_mode = recording_word(state + 8) & 0xffu;
    recording_word(output + 0x30) = selector;
    recording_word(output + 0x2c) = low_mode;
    recording_word(output + 0x28) = 0;
    if ((recording_word(state + 12) & mask & 0xfffu) != 0)
        recording_word(output + 0x28) = 1;
    if (((recording_word(state + 12) >> 12) & mask & 0xfffu) != 0)
        recording_word(output + 0x28) |= 2u;

    const auto real = [](const void* field) -> volatile float& {
        return *static_cast<volatile float*>(const_cast<void*>(field));
    };
    auto& factor = real(homes + 7);
    if (!(static_cast<long double>(factor) > real(&nr::physics::track_zero_006ea454)))
        return;
    long double inverse = real(&nr::physics::track_one_006e97d8);
    inverse -= factor;
    for (unsigned i = 0; i != 2; ++i) {
        auto& position = real(output + 4 + i * 4);
        const long double to = inverse * position;
        const long double from = static_cast<long double>(real(homes + 4 + i)) * factor;
        position = static_cast<float>(to + from);
    }
    const auto& turn = real(core::auxiliary_turn_006ee484);
    const auto& pi = real(core::track_frame_angle_006f4a4c);
    auto& base_angle = real(homes + 3);
    const long double lower = static_cast<long double>(base_angle) - pi;
    real(homes) = static_cast<float>(lower);
    long double angle = real(homes + 6);
    const long double rounded_lower = real(homes);
    while (angle < rounded_lower)
        angle += turn;
    const long double upper = static_cast<long double>(base_angle) + pi;
    while (angle > upper)
        angle -= turn;
    const long double base = inverse * base_angle;
    angle *= factor;
    real(output + 0x10) = static_cast<float>(base + angle);
}

namespace recording_extended_abi {
// Regcall passes ST0 and reads only the imported helper's EAX result.
std::uint32_t __attribute__((regcall)) ftol_low(long double)
    __asm__("__ftol");
}

// Main 00502690..0050271A, 139 bytes. Keep all public homes live across the timing providers.
__declspec(noinline) void __cdecl seek_recording_backward_00502690(std::uint32_t, std::uint32_t, float) {
    auto* incoming = reinterpret_cast<const volatile std::uint32_t*>(
        static_cast<const unsigned char*>(__builtin_frame_address(0)) + 8);
    const auto rate = task_rate_005f7c50();
    long double interval = static_cast<long double>(rate);
    interval = interval * *reinterpret_cast<const volatile float*>(incoming + 2);
    auto steps = static_cast<std::int32_t>(recording_extended_abi::ftol_low(interval));
    const auto count = recording_word(recording_record_count_00b8e586);
    if (steps >= static_cast<std::int32_t>(count)) {
        const auto oldest = recording_word(recording_oldest_00b70dbc);
        set_recording_position_00501f70(oldest, 0, 0);
        return;
    }
    auto current = incoming[0];
    auto index = incoming[1];
    std::uint32_t previous = 0;
    if (current != 0) {
        while (steps > 0) {
            previous = current;
            current = previous_record_00501ee0(current);
            --steps;
            --index;
            if (current == 0) break;
        }
    }
    if (current == 0) {
        current = previous;
        ++index;
    }
    set_recording_position_00501f70(current, index, 0);
}

// Main 00503480..00503694, 533 bytes. Float stores retain the native rounding boundaries.
__declspec(noinline) bool __cdecl advance_controller_playback_00503480(std::int32_t) {
    auto* direction = reinterpret_cast<const volatile std::int32_t*>(
        static_cast<const unsigned char*>(__builtin_frame_address(0)) + 8);
    auto current = recording_word(recording_playback_cursor_00b8e59e);
    std::int32_t selected_direction;
    for (;;) {
        selected_direction = *direction;
        if (selected_direction > 0) {
            const auto next = next_controller_record_00501ea0(current);
            if (next == 0) return false;
            const auto old = recording_word(recording_playback_cursor_00b8e59e);
            if ((recording_byte(old + 6u) & 1u) != 0) {
                reset_recorded_state_005020e0(1);
                const auto fresh = recording_word(recording_playback_cursor_00b8e59e);
                const auto linked = (recording_byte(fresh + 6u) & 4u) == 0;
                auto* transition = recording_transition_00503470();
                const auto state = recording_word(reinterpret_cast<std::uint8_t*>(transition) + 4u);
                transition->set_linked_00568d10(state, linked, 0.1f);
            }
            recording_word(recording_playback_remaining_00b8e5a2) = recording_word(recording_playback_remaining_00b8e5a2) + 1u;
            current = next;
            recording_word(recording_playback_cursor_00b8e59e) = current;
        } else if (selected_direction < 0) {
            const auto previous = previous_record_00501ee0(current);
            if (previous == 0) return false;
            if ((recording_byte(previous + 6u) & 1u) != 0) {
                reset_recorded_state_005020e0(1);
                const auto linked = (recording_byte(previous + 6u) & 4u) == 0;
                auto* transition = recording_transition_00503470();
                const auto state = recording_word(reinterpret_cast<std::uint8_t*>(transition) + 4u);
                transition->set_linked_00568d10(state, linked, 0.1f);
            }
            recording_word(recording_playback_remaining_00b8e5a2) = recording_word(recording_playback_remaining_00b8e5a2) - 1u;
            current = previous;
            recording_word(recording_playback_cursor_00b8e59e) = current;
        }
        if (selected_direction == 0) break;
        if (current == 0) return false;
        if ((recording_byte(current + 6u) & 2u) == 0) break;
    }
    if (current == 0) return false;

    float time;
    const auto speed = recording_word(recording_speed_00b8e5aa);
    if (speed == 0) {
        const auto numerator = *direction;
        const float rounded = static_cast<float>(static_cast<long double>(numerator));
        const auto rate = task_rate_005f7c50();
        const long double divisor = static_cast<long double>(rate);
        time = static_cast<float>(static_cast<long double>(rounded) / divisor);
    } else {
        const auto reciprocal = recording_byte(reinterpret_cast<std::uintptr_t>(recording_reciprocal_00b8e5ae));
        const auto fresh_speed = static_cast<std::int32_t>(recording_word(recording_speed_00b8e5aa));
        long double value = static_cast<long double>(fresh_speed);
        if (reciprocal != 0) {
            const auto one = *static_cast<const volatile float*>(&nr::physics::track_one_006e97d8);
            value = static_cast<long double>(one) / value;
        }
        time = static_cast<float>(value);
    }
    const auto time_bits = __builtin_bit_cast(std::uint32_t, time);
    begin_recorded_step_005ab450(time_bits);
    current = recording_word(recording_playback_cursor_00b8e59e);
    const auto tick = recording_half(current + 4u) & 0x3ffu;
    auto remaining = static_cast<std::uint32_t>(recording_half(current)) - 8u;
    auto event = current + 8u;
    set_recorded_tick_005aa680(tick);
    const bool had_events = static_cast<std::int32_t>(remaining) > 0;
    while (static_cast<std::int32_t>(remaining) > 0) {
        if (event == recording_word(&recording_end_address_00b70db8))
            event = recording_word(&nr::physics::default_model_word_00b70db0);
        const auto kind = recording_half(event);
        if (has_recorded_handler_005ab230(kind)) {
            const auto length = static_cast<std::uint32_t>(recording_half(event + 2u)) - 4u;
            const auto current_kind = recording_half(event);
            const auto handler = recorded_handler_005ab350(current_kind);
            handler(current_kind, length, reinterpret_cast<void*>(event + 4u), time_bits);
        }
        const auto size_address = event + 2u;
        const auto padding = controller_event_alignment_005ad630(event + recording_half(size_address));
        const auto removed = static_cast<std::uint32_t>(recording_half(size_address)) + padding;
        const auto advanced = static_cast<std::uint32_t>(recording_half(size_address)) + padding;
        remaining -= removed;
        event += advanced;
    }
    if (had_events) selected_direction = *direction;
    end_recorded_step_005ab480(time_bits);
    update_recorded_models_00503700(selected_direction);
    update_recording_deadline_005036a0();
    return true;
}

// NR2003.exe 00507B90..00507BC8, 57 bytes. Read the wanted WORD only after first success.
__declspec(noinline) std::uint8_t __cdecl find_recorded_effect_kind_00507b90(std::uint32_t* cursor, std::uint32_t) {
    if (next_recorded_effect_00508050(cursor) == 0) return 0;
    auto* homes = reinterpret_cast<volatile std::uint32_t*>(
        static_cast<unsigned char*>(__builtin_frame_address(0)) + 8);
    const auto wanted = recording_half(reinterpret_cast<std::uintptr_t>(homes + 1));
    for (;;) {
        const auto current = recording_word(cursor);
        const auto descriptor = recording_word(reinterpret_cast<void*>(current + 4u));
        if (recording_half(descriptor) == wanted) return 1;
        if (next_recorded_effect_00508050(cursor) == 0) return 0;
    }
}

// NR2003.exe 00508600..0050863A, 59 bytes. Zero the real output before the first real next.
__declspec(noinline) std::uint8_t __cdecl find_recorded_resource_00508600(std::uint32_t* cursor, std::uint32_t) {
    recording_word(cursor) = 0;
    if (next_recorded_resource_005086b0(cursor) == 0) return 0;
    auto* homes = reinterpret_cast<volatile std::uint32_t*>(
        static_cast<unsigned char*>(__builtin_frame_address(0)) + 8);
    const auto wanted = homes[1];
    for (;;) {
        const auto current = recording_word(cursor);
        if (recording_word(reinterpret_cast<void*>(current + 4u)) == wanted) return 1;
        if (next_recorded_resource_005086b0(cursor) == 0) return 0;
    }
}
}

namespace nr2003::network {
namespace {
void* effect_pointer(std::uint32_t address) { return reinterpret_cast<void*>(address); }
}

// NR2003.exe 00507A90..00507AD6, 71 bytes. Clear the native private holder before reading arg1.
__declspec(noinline) void __cdecl complete_recorded_effect_reference_00507a90(void*) {
    auto* home = reinterpret_cast<std::uint32_t*>(
        static_cast<unsigned char*>(__builtin_frame_address(0)) + 8);
    std::uint32_t temporary;
    const auto holder = clear_session_object_holder_004ed0c0(reinterpret_cast<void**>(&temporary));
    const auto record = recording_word(home);
    const auto previous = recording_word(effect_pointer(record + 12u));
    if (previous != recording_word(effect_pointer(holder))) {
        if (previous != 0) {
            const auto count = recording_word(effect_pointer(previous + 4u)) - 1u;
            recording_word(effect_pointer(previous + 4u)) = count;
            if (count == 0) {
                const auto table = recording_word(effect_pointer(previous));
                const auto target = recording_word(effect_pointer(table));
                reinterpret_cast<void (__thiscall*)(void*, std::uint32_t)>(target)(effect_pointer(previous), 1);
            }
        }
        const auto replacement = recording_word(effect_pointer(holder));
        recording_word(effect_pointer(record + 12u)) = replacement;
        if (replacement != 0)
            recording_word(effect_pointer(replacement + 4u)) = recording_word(effect_pointer(replacement + 4u)) + 1u;
    }
    release_session_object_holder_004ed160(reinterpret_cast<void**>(&temporary));
}

// NR2003.exe 00507B40..00507B8E, 79 bytes. The real incoming arg1 home is the cleared holder.
__declspec(noinline) void __cdecl release_recorded_effect_reference_00507b40(void*) {
    auto* home = reinterpret_cast<std::uint32_t*>(
        static_cast<unsigned char*>(__builtin_frame_address(0)) + 8);
    const auto record = recording_word(home);
    recording_word(effect_pointer(record)) = 0;
    recording_word(effect_pointer(record + 4u)) = 0;
    const auto holder = clear_session_object_holder_004ed0c0(reinterpret_cast<void**>(home));
    const auto previous = recording_word(effect_pointer(record + 12u));
    if (previous != recording_word(effect_pointer(holder))) {
        if (previous != 0) {
            const auto count = recording_word(effect_pointer(previous + 4u)) - 1u;
            recording_word(effect_pointer(previous + 4u)) = count;
            if (count == 0) {
                const auto table = recording_word(effect_pointer(previous));
                const auto target = recording_word(effect_pointer(table));
                reinterpret_cast<void (__thiscall*)(void*, std::uint32_t)>(target)(effect_pointer(previous), 1);
            }
        }
        const auto replacement = recording_word(effect_pointer(holder));
        recording_word(effect_pointer(record + 12u)) = replacement;
        if (replacement != 0)
            recording_word(effect_pointer(replacement + 4u)) = recording_word(effect_pointer(replacement + 4u)) + 1u;
    }
    release_session_object_holder_004ed160(reinterpret_cast<void**>(home));
}
}

namespace nr2003::network {
// NR2003.exe 00508810..00508829, 26 bytes. Payload home precedes the fresh playback-cursor read.
__declspec(noinline) void __cdecl recording_callback_00508810(std::uint32_t, std::uint32_t, void*, std::uint32_t) {
    auto* homes = reinterpret_cast<volatile std::uint32_t*>(
        static_cast<unsigned char*>(__builtin_frame_address(0)) + 8);
    const auto payload = homes[2];
    const auto record_cursor = recording_word(recording_playback_cursor_00b8e59e);
    (void)insert_recorded_effect_00507900(record_cursor, reinterpret_cast<void*>(payload - 4u), 0);
}

// NR2003.exe 00508830..00508849, 26 bytes.
__declspec(noinline) void __cdecl recording_callback_00508830(std::uint32_t, std::uint32_t, void*, std::uint32_t) {
    auto* homes = reinterpret_cast<volatile std::uint32_t*>(
        static_cast<unsigned char*>(__builtin_frame_address(0)) + 8);
    const auto payload = homes[2];
    const auto record_cursor = recording_word(recording_playback_cursor_00b8e59e);
    (void)insert_recorded_effect_00507900(record_cursor, reinterpret_cast<void*>(payload - 4u), 0);
}

// NR2003.exe 00508850..00508869, 26 bytes.
__declspec(noinline) void __cdecl recording_callback_00508850(std::uint32_t, std::uint32_t, void*, std::uint32_t) {
    auto* homes = reinterpret_cast<volatile std::uint32_t*>(
        static_cast<unsigned char*>(__builtin_frame_address(0)) + 8);
    const auto payload = homes[2];
    const auto record_cursor = recording_word(recording_playback_cursor_00b8e59e);
    (void)insert_recorded_effect_00507900(record_cursor, reinterpret_cast<void*>(payload - 4u), 0);
}

// NR2003.exe 00508AC0..00508AD9, 26 bytes.
__declspec(noinline) void __cdecl recording_callback_00508ac0(std::uint32_t, std::uint32_t, void*, std::uint32_t) {
    auto* homes = reinterpret_cast<volatile std::uint32_t*>(
        static_cast<unsigned char*>(__builtin_frame_address(0)) + 8);
    const auto payload = homes[2];
    const auto record_cursor = recording_word(recording_playback_cursor_00b8e59e);
    (void)insert_recorded_effect_00507900(record_cursor, reinterpret_cast<void*>(payload - 4u), 0);
}
}
