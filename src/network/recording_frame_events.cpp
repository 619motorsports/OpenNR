#include "recording_playback_reset.h"
#include "core/game_server_session_transition.h"
#include "core/vehicle_state_startup.h"
#include "menus/sound_curves.h"
#include "physics/track_coordinates.h"
#include "physics/track_initialization.h"
#include "physics/track_model_resources.h"

#if !defined(NR2003_EXTENDED_X87) || !defined(__clang__) || !defined(__i386__)
#error Recording frame events require their Clang i386 compiler rule.
#endif
static_assert(sizeof(void*) == 4 && __LDBL_MANT_DIG__ == 64 && __LDBL_MAX_EXP__ == 16384);

namespace nr2003::network {
namespace frame_event_abi {
// Pass the rounded frame inputs without reloading them through ST0.
void __cdecl calculate_track_frame_words(void*, std::uint32_t, std::uint32_t, std::uint32_t)
    __asm__("?calculate_track_frame_005f5960@physics@nr@@YAXPAXMMM@Z");
}

namespace {
using Word = std::uint32_t;

// Main 006F4A64..006F4A77, referenced only by this callback.
constexpr float delta_angle_scale = 0x1.921fb6p-10f;
constexpr float delta_position_scale = 0x1p-6f;
constexpr float base_angle_scale = 0x1.921fb6p-9f;
constexpr float distance_scale = 0x1p-9f;
constexpr float offset_scale = 0x1p-8f;

__forceinline std::int32_t signed_field(Word word, unsigned start, unsigned width) {
    return static_cast<std::int32_t>(word << (32u - start - width)) >> (32u - width);
}

__forceinline const volatile float& frame_real(const void* address) {
    return *static_cast<const volatile float*>(address);
}

__forceinline Word rounded_word(long double value) {
    return __builtin_bit_cast(Word, static_cast<float>(value));
}

__forceinline Word wrapped_angle(long double angle) {
    const auto& turn = frame_real(core::auxiliary_turn_006ee484);
    const bool subtract_turn = angle >= turn;
    volatile float rounded = static_cast<float>(angle);
    if (subtract_turn) {
        do { angle -= turn; } while (angle >= turn);
        rounded = static_cast<float>(angle);
    }
    const auto& zero = frame_real(&nr::physics::track_zero_006ea454);
    if (angle < zero) {
        do { angle += turn; } while (angle < zero);
        rounded = static_cast<float>(angle);
    }
    return recording_word(const_cast<const float*>(&rounded));
}
}

// Main 00524EC0..0052550F. Only rows with a consumed record advance the packed cursor.
__declspec(noinline) void __cdecl recording_callback_00524ec0(
    Word, Word, void*, Word) {
    const auto* homes = reinterpret_cast<const volatile Word*>(
        static_cast<const unsigned char*>(__builtin_frame_address(0)) + 8);
    if (homes[1] < 16u)
        return;
    const auto* packet = reinterpret_cast<const std::uint8_t*>(homes[2]);
    const Word offset_bits = recording_word(packet + 4);
    const Word distance_bits = recording_word(packet);
    const Word offset = rounded_word(static_cast<long double>(signed_field(offset_bits, 0, 17)) * offset_scale);
    const Word distance = rounded_word(static_cast<long double>((distance_bits >> 2) & 0x1ffffffu) * distance_scale);
    Word frame[0x58 / sizeof(Word)]; // The native track cache at +0x54 starts with the incoming stack contents.
    frame_event_abi::calculate_track_frame_words(frame, distance, offset, 0);

    const Word base_angle_bits = recording_word(packet + 4);
    const Word type = recording_word(packet) & 3u;
    const Word base_angle = rounded_word(static_cast<long double>((base_angle_bits >> 17) & 0x7ffu) * base_angle_scale);
    if (type == 3)
        return;

    const auto* cursor = packet;
    Word x = 0, y = 0, angle = 0;
    if (type == 1) {
        cursor += 0x14;
    } else if (type == 2) {
        const Word position_delta = recording_word(packet + 0x10);
        cursor += 0x18;
        const Word angle_delta = recording_word(packet + 0x14);
        x = rounded_word(static_cast<long double>(signed_field(position_delta, 12, 9)) * delta_position_scale
            + frame_real(frame));
        y = rounded_word(static_cast<long double>(signed_field(position_delta, 21, 9)) * delta_position_scale
            + frame_real(frame + 1));
        angle = wrapped_angle(static_cast<long double>(signed_field(angle_delta, 0, 10)) * delta_angle_scale
            + __builtin_bit_cast(float, base_angle));
    }

    const auto selected_model = nr2003::core::selected_server_model_0055ab00();
    const bool live_rows = (recording_word(packet + 8) & 0xffu) == static_cast<Word>(selected_model);
    if (live_rows && nr::physics::track_model_group_count_0040ecf0() <= 0)
        return;
    const auto rows = reinterpret_cast<std::uintptr_t>(recording_frame_rows_00bcf868);
    Word group = 0;
    do {
        const Word selector = live_rows ? group : recording_word(core::auxiliary_group_selectors_0074ba58 + group);
        const Word mask = (1u << (selector & 31u)) & 0xfffu;
        const bool has_record = type != 0 && (recording_word(packet + 0x10) & mask) != 0;
        // Type 2 reads the record before the mode word; type 1 does so only after the mode test.
        const Word early_record = type == 2 && has_record ? recording_word(cursor) : 0;
        const Word modes = recording_word(packet + 8);
        const bool base_pose = ((modes >> 8) & mask) != 0;
        const Word row_offset = live_rows ? group * 0x34u : 0x240u + (group + (modes & 0xffu) * 2u) * 0x34u;
        auto* const row = reinterpret_cast<void*>(rows + row_offset);
        if (has_record && (type == 2 || base_pose)) {
            const Word record = type == 2 ? early_record : recording_word(cursor);
            const Word magnitude = rounded_word(static_cast<long double>(record & 0xffffu)
                * frame_real(nr::physics::track_constant_006ea478));
            if (base_pose) {
                set_recorded_frame_row_00523de0(row, packet, frame, base_angle, 0, 0, 0, 0, magnitude, selector);
            } else {
                const auto blend_byte = recording_byte(reinterpret_cast<std::uintptr_t>(cursor) + 2u);
                const Word blend = rounded_word(static_cast<long double>(blend_byte)
                    * frame_real(&menus::bezier_curve_sample_step_006f3820));
                set_recorded_frame_row_00523de0(row, packet, frame, base_angle, x, y, angle, blend, magnitude, selector);
            }
            cursor += 4;
        } else if (base_pose) {
            set_recorded_frame_row_00523de0(row, packet, frame, base_angle, 0, 0, 0, 0, 0, selector);
        }
        ++group;
    } while (live_rows ? static_cast<std::int32_t>(group) < nr::physics::track_model_group_count_0040ecf0() : group < 2);
}
}
