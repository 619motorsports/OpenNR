#if !defined(NR2003_EXTENDED_X87)
#error This unit requires the extended recording compiler rule.
#endif
#include "recording_lifecycle.h"
#include "recording_metadata.h"
#include "recording_handler_startup.h"
#include "recording_playback.h"
#include "recording_ambient.h"
#include "recording_effect_queue.h"
#include "session_activation.h"
#include "socket_service.h"
#include "core/car_resources.h"
#include "core/background_configuration_file.h"
#include "core/crt_formatted_output.h"
#include "core/game_server_session_transition.h"
#include "core/game_server_track_updates.h"
#include "core/short_model_decode.h"
#include "core/task_scheduler.h"
#include "graphics/main_model_render_selection.h"
#include "menus/audio_buffer_layout.h"
#include "menus/audio_startup.h"
#include "menus/menu_voice_lifecycle.h"
#include "menus/view_object_initialize.h"
#include "menus/sound_curves.h"
#include "physics/pit_lane_query.h"
#include "physics/track_coordinates.h"
#include <cstring>

#pragma STDC FENV_ACCESS ON
static_assert(__LDBL_MANT_DIG__ == 64 && __LDBL_MAX_EXP__ == 16384);

namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];
}

namespace nr2003::network {
const float recording_track_scale_006f7148 = 0x1.c3870ep-5f;
const float recording_track_scale_006f7154 = 0x1.2e5cbap+0f;
const char recording_lesson_name_00748f54[] = "lesson";
const char recording_lesson_format_00748f5c[] = "%s\\%s";
const char recording_exchange_name_00748f64[] = "exports_imports";
const char recording_exchange_format_00748f74[] = "%s\\%s";

namespace {
constexpr auto* recording_resource_rows_00b73dfe =
    core::main_zero_state_00761000 + (0x00b73dfeu - 0x00761000u);
constexpr std::uint32_t recording_resource_dwords = 0x44c0u;
constexpr auto* recording_resource_count_00b850fe =
    recording_resource_rows_00b73dfe + recording_resource_dwords * sizeof(std::uint32_t);

#pragma pack(push, 1)
struct RecordingFloat { volatile float value; };
#pragma pack(pop)
static_assert(sizeof(RecordingFloat) == 4 && alignof(RecordingFloat) == 1);
volatile float& recording_float(const volatile void* address) {
    return reinterpret_cast<volatile RecordingFloat*>(const_cast<volatile void*>(address))->value;
}
__forceinline void clear_recording_dwords(std::uint8_t* destination, std::uint32_t count) {
    std::memset(destination, 0, count * sizeof(std::uint32_t));
}
void* pointer(std::uint32_t address) { return reinterpret_cast<void*>(address); }
}

// NR2003.exe 005AC9E0..005ACA16: sample the payload home only after both real model calls.
__declspec(noinline) void __cdecl recording_callback_005ac9e0(std::uint32_t, std::uint32_t, void*, std::uint32_t) {
    auto* homes = reinterpret_cast<volatile std::uint32_t*>(
        static_cast<unsigned char*>(__builtin_frame_address(0)) + 8);
    const auto index = static_cast<std::uint32_t>(core::selected_server_model_0055ab00());
    auto* model = static_cast<std::uint8_t*>(recorded_model_at_005aa360(index));
    const auto value = recording_word(reinterpret_cast<void*>(homes[2])) & 63u;
    const long double scaled = static_cast<long double>(value)
                            * recording_float(&core::session_packet_sixty_third_006f5834);
    recording_float(model + 0x15acu) = static_cast<float>(scaled);
}

// NR2003.exe 005ACA50..005ACC25, 470 bytes. Keep every field read after the preceding store.
__declspec(noinline) void __cdecl recording_callback_005aca50(std::uint32_t, std::uint32_t, void*, std::uint32_t) {
    auto* homes = reinterpret_cast<volatile std::uint32_t*>(
        static_cast<unsigned char*>(__builtin_frame_address(0)) + 8);
    const auto index = static_cast<std::uint32_t>(core::selected_server_model_0055ab00());
    auto* model = static_cast<std::uint8_t*>(recorded_model_at_005aa360(index));
    auto* data = reinterpret_cast<std::uint8_t*>(homes[2]);
    recording_word(model + 0x120bu) = recording_word(data) & 7u;
    {
        const auto value = (recording_word(data) >> 3u) & 63u;
        const long double scaled = static_cast<long double>(value)
                                * recording_float(&core::session_packet_sixty_third_006f5834);
        recording_float(model + 0x11cbu) = static_cast<float>(scaled);
    }
    {
        const auto value = (recording_word(data) >> 9u) & 63u;
        const long double scaled = static_cast<long double>(value)
                                * recording_float(&core::session_packet_sixty_third_006f5834);
        recording_float(model + 0x11dbu) = static_cast<float>(scaled);
    }
    {
        const auto value = (recording_word(data) >> 15u) & 63u;
        const long double scaled = static_cast<long double>(value)
                                * recording_float(&core::session_packet_sixty_third_006f5834);
        recording_float(model + 0x11ebu) = static_cast<float>(scaled);
    }
    recording_word(model + 0x120fu) = (recording_word(data) >> 21u) & 7u;
    homes[2] = recording_byte(reinterpret_cast<std::uintptr_t>(data + 3u)) & 63u;
    {
        const long double value = static_cast<long double>(static_cast<std::int32_t>(homes[2]));
        const long double scaled = value * recording_float(&core::session_packet_sixty_third_006f5834);
        recording_float(model + 0x11cfu) = static_cast<float>(scaled);
    }
    {
        const auto value = recording_word(data + 4u) & 63u;
        const long double scaled = static_cast<long double>(value)
                                * recording_float(&core::session_packet_sixty_third_006f5834);
        recording_float(model + 0x11dfu) = static_cast<float>(scaled);
    }
    {
        const auto value = (recording_word(data + 4u) >> 6u) & 63u;
        const long double scaled = static_cast<long double>(value)
                                * recording_float(&core::session_packet_sixty_third_006f5834);
        recording_float(model + 0x11efu) = static_cast<float>(scaled);
    }
    recording_word(model + 0x1213u) = (recording_word(data + 4u) >> 12u) & 7u;
    {
        const auto value = (recording_word(data + 4u) >> 15u) & 63u;
        const long double scaled = static_cast<long double>(value)
                                * recording_float(&core::session_packet_sixty_third_006f5834);
        recording_float(model + 0x11d3u) = static_cast<float>(scaled);
    }
    {
        const auto value = (recording_word(data + 4u) >> 21u) & 63u;
        const long double scaled = static_cast<long double>(value)
                                * recording_float(&core::session_packet_sixty_third_006f5834);
        recording_float(model + 0x11e3u) = static_cast<float>(scaled);
    }
    {
        const auto value = recording_word(data + 8u) & 63u;
        const long double scaled = static_cast<long double>(value)
                                * recording_float(&core::session_packet_sixty_third_006f5834);
        recording_float(model + 0x11f3u) = static_cast<float>(scaled);
    }
    recording_word(model + 0x1217u) = (recording_word(data + 8u) >> 6u) & 7u;
    {
        const auto value = (recording_word(data + 8u) >> 9u) & 63u;
        const long double scaled = static_cast<long double>(value)
                                * recording_float(&core::session_packet_sixty_third_006f5834);
        recording_float(model + 0x11d7u) = static_cast<float>(scaled);
    }
    {
        const auto value = (recording_word(data + 8u) >> 15u) & 63u;
        const long double scaled = static_cast<long double>(value)
                                * recording_float(&core::session_packet_sixty_third_006f5834);
        recording_float(model + 0x11e7u) = static_cast<float>(scaled);
    }
    {
        const auto value = (recording_word(data + 8u) >> 21u) & 63u;
        const long double scaled = static_cast<long double>(value)
                                * recording_float(&core::session_packet_sixty_third_006f5834);
        recording_float(model + 0x11f7u) = static_cast<float>(scaled);
    }
}

// NR2003.exe 005ACC30..005ACCC6: reread the payload after each public float store.
__declspec(noinline) void __cdecl recording_callback_005acc30(std::uint32_t, std::uint32_t, void*, std::uint32_t) {
    auto* homes = reinterpret_cast<volatile std::uint32_t*>(
        static_cast<unsigned char*>(__builtin_frame_address(0)) + 8);
    const auto index = static_cast<std::uint32_t>(core::selected_server_model_0055ab00());
    auto* model = static_cast<std::uint8_t*>(recorded_model_at_005aa360(index));
    auto* data = reinterpret_cast<std::uint8_t*>(homes[2]);
    {
        const auto value = recording_word(data) & 127u;
        const long double scaled = static_cast<long double>(value)
                                * recording_float(&recording_track_scale_006f7154);
        recording_float(model + 0x1520u) = static_cast<float>(scaled);
    }
    {
        const auto value = (recording_word(data) >> 7u) & 127u;
        const long double scaled = static_cast<long double>(value)
                                * recording_float(&recording_track_scale_006f7154);
        recording_float(model + 0x1524u) = static_cast<float>(scaled);
    }
    {
        const auto value = (recording_word(data) >> 14u) & 127u;
        const long double scaled = static_cast<long double>(value)
                                * recording_float(&recording_track_scale_006f7148);
        recording_float(model + 0x1528u) = static_cast<float>(scaled);
    }
    const auto value = static_cast<std::int32_t>((recording_word(data) >> 21u) & 1023u);
    const long double decoded = core::unpack_track_descriptor_005beaf0(recording_descriptor_00e733e8, value);
    recording_float(model + 0x1518u) = static_cast<float>(decoded);
}

// NR2003.exe 005ACD30..005ACD6C: each unsigned BYTE replaces the actual third argument word.
__declspec(noinline) void __cdecl recording_callback_005acd30(std::uint32_t, std::uint32_t, void*, std::uint32_t) {
    auto* homes = reinterpret_cast<volatile std::uint32_t*>(
        static_cast<unsigned char*>(__builtin_frame_address(0)) + 8);
    auto* payload = reinterpret_cast<std::uint8_t*>(homes[2]);
    const auto index = static_cast<std::uint32_t>(recording_byte(reinterpret_cast<std::uintptr_t>(payload)));
    auto* model = static_cast<std::uint8_t*>(recorded_model_at_005aa360(index));
    for (std::uint32_t channel = 1; channel != 4; ++channel) {
        homes[2] = recording_byte(reinterpret_cast<std::uintptr_t>(payload + channel));
        const long double value = static_cast<long double>(static_cast<std::int32_t>(homes[2]));
        const long double scaled = value * recording_float(&menus::bezier_curve_sample_step_006f3820);
        recording_float(model + 0x119au + (channel - 1u) * 4u) = static_cast<float>(scaled);
    }
}

// NR2003.exe 005934D0..005934EB: retain the signed BYTE, incoming-home write, and final binary32 store.
__declspec(noinline) void __cdecl recording_callback_005934d0(std::uint32_t, std::uint32_t, void*, std::uint32_t) {
    auto* homes = reinterpret_cast<volatile std::uint32_t*>(
        static_cast<unsigned char*>(__builtin_frame_address(0)) + 8);
    const auto input = *reinterpret_cast<const volatile std::int8_t*>(homes[2]);
    homes[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(input));
    const long double value = static_cast<long double>(static_cast<std::int32_t>(homes[2]));
    const long double scaled = value * recording_float(&menus::bezier_curve_sample_step_006f3820);
    recording_float(ambient_voice_state_00d8c308 + 12u) = static_cast<float>(scaled);
}

// NR2003.exe 005ACCD0..005ACD21: each field is sampled after the preceding real setter.
__declspec(noinline) void __cdecl recording_callback_005accd0(std::uint32_t, std::uint32_t, void*, std::uint32_t) {
    auto* homes = reinterpret_cast<volatile std::uint32_t*>(
        static_cast<unsigned char*>(__builtin_frame_address(0)) + 8);
    auto* data = reinterpret_cast<std::uint8_t*>(homes[2]);
    const auto packed_selection = static_cast<std::uint16_t>(
        recording_half(reinterpret_cast<std::uintptr_t>(data + 2u)) << 4u);
    const auto selection = static_cast<std::int32_t>(static_cast<std::int16_t>(packed_selection)) >> 8;
    set_recorded_selection_005aa6f0(static_cast<std::uint32_t>(selection));
    set_recorded_row_005aa720(recording_byte(reinterpret_cast<std::uintptr_t>(data + 2u)) & 15u);
    set_recorded_session_005aa770(recording_half(reinterpret_cast<std::uintptr_t>(data + 2u)) >> 12u);
    set_recorded_class_005aa780(recording_byte(reinterpret_cast<std::uintptr_t>(data + 1u)));
    const long double time = static_cast<long double>(recording_float(data + 4u));
    set_recorded_time_005aa750(static_cast<double>(time));
}

// NR2003.exe 005ACE10..005ACE6C, 93 bytes. Unordered steps skip restoration but still clear seen marks.
__declspec(noinline) void __cdecl recording_callback_005ace10(std::uint32_t, std::uint32_t) {
    auto* homes = reinterpret_cast<volatile std::uint32_t*>(
        static_cast<unsigned char*>(__builtin_frame_address(0)) + 8);
    const long double step = static_cast<long double>(recording_float(homes + 1));
    const long double zero = static_cast<long double>(recording_float(&nr::physics::track_zero_006ea454));
    const auto seen = reinterpret_cast<std::uintptr_t>(recording_descriptor_00e73430) + 0x34u;
    if (step < zero) {
        for (std::uint32_t index = 0; index != 48; ++index) {
            if (recording_byte(seen + index) != 0) {
                auto* model = static_cast<std::uint8_t*>(recorded_model_at_005aa360(index));
                auto* cached = recording_handler_table_00e6fab8 + 0x2408u + index * 104u;
                for (std::uint32_t offset = 0; offset != 104; offset += 4)
                    recording_word(model + 0x1493u + offset) = recording_word(cached + offset);
            }
        }
    }
    for (std::uint32_t offset = 0; offset != 48; offset += 4)
        recording_word(reinterpret_cast<void*>(seen + offset)) = 0;
}

// NR2003.exe 005ACF10..005ACF59, 74 bytes. Capture one payload DWORD after the signalling comparison.
__declspec(noinline) void __cdecl recording_callback_005acf10(std::uint32_t, std::uint32_t, void*, std::uint32_t) {
    auto* homes = reinterpret_cast<volatile std::uint32_t*>(
        static_cast<unsigned char*>(__builtin_frame_address(0)) + 8);
    const long double step = static_cast<long double>(recording_float(homes + 3));
    const long double zero = static_cast<long double>(recording_float(&nr::physics::track_zero_006ea454));
    if (!(step >= zero)) {
        const auto delta = recording_word(reinterpret_cast<void*>(homes[2]));
        recording_word(recording_descriptor_00e73430 + 0x74u) = 0u - delta;
        return;
    }
    const auto delta = recording_word(reinterpret_cast<void*>(homes[2]));
    auto* auxiliary = recording_auxiliary_00e4d4c8;
    for (std::uint32_t index = 0; index != 48; ++index) {
        reinterpret_cast<core::ServerSessionAuxiliary*>(auxiliary)->shift_ticks_005a0b20(delta);
        auxiliary += 0x32cu;
    }
}

// NR2003.exe 005ACF60..005ACFBC: preserve the incoming-home write and x87 product before binary64.
__declspec(noinline) void __cdecl recording_callback_005acf60(std::uint32_t, std::uint32_t, void*, std::uint32_t) {
    auto* homes = reinterpret_cast<volatile std::uint32_t*>(
        static_cast<unsigned char*>(__builtin_frame_address(0)) + 8);
    auto* data = reinterpret_cast<std::uint8_t*>(homes[2]);
    set_recorded_selection_005aa6f0(recording_word(data) & 15u);
    set_recorded_session_005aa770((recording_word(data) >> 4u) & 15u);
    homes[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(recording_word(data)) >> 8);
    const long double count = static_cast<long double>(static_cast<std::int32_t>(homes[2]));
    const float scale = __builtin_bit_cast(float, menus::audio_percent_scale_006ea4a4);
    const long double time = count * static_cast<long double>(scale);
    set_recorded_time_005aa750(static_cast<double>(time));
    auto* configuration = core::background_configuration_0055a680();
    const auto index = recording_word(data) & 15u;
    if (static_cast<std::int32_t>(index) <
        static_cast<std::int32_t>(recording_word(configuration + 0x67u))) {
        const auto raw_class = recording_half(reinterpret_cast<std::uintptr_t>(configuration + 0x6bu + index * 8u));
        const auto class_id = static_cast<std::int32_t>(static_cast<std::int16_t>(raw_class));
        set_recorded_class_005aa780(static_cast<std::uint32_t>(class_id));
    }
}

// Main 00507880 tail-transfers to the seek cleanup, including its holder releases.
__declspec(noinline) void __cdecl initialize_recording_ranges_00507880() {
    [[clang::musttail]] return clear_recorded_seek_effects_00507890();
}

// Main 00507890..005078F9 uses the same holder operation as 00507A90,
// including on rows whose event and record are already empty.
__declspec(noinline) void __cdecl clear_recorded_seek_effects_00507890() {
  for (std::uint32_t offset = 0; offset != 0x200u; offset += 0x10u) {
    auto *const row = recording_effects_00b85102 + offset;
    recording_word(row) = 0;
    recording_word(row + 4) = 0;
    recording_word(row + 8) = 0;
    complete_recorded_effect_reference_00507a90(row);
  }
}

// Main 005080A0..005080DA. Clear both heads and 256 slots before linking the free list.
__declspec(noinline) void __cdecl initialize_recording_effects_005080a0() {
    constexpr auto* heads = core::main_zero_state_00761000 + (0x00b725f2u - 0x00761000u);
    constexpr auto* first = heads + 8u;
    constexpr auto* last = first + 255u * 0x14u;
    clear_recording_dwords(heads, 0x502u);
    for (auto* row = first; row != last; row += 0x14u)
        recording_word(row + 0x10u) = reinterpret_cast<std::uintptr_t>(row + 0x14u);
    recording_word(heads) = 0;
    recording_word(heads + 4u) = reinterpret_cast<std::uintptr_t>(first);
}

// Main 005086E0..005086F5. The count follows the bulk clear, before the seek rows.
__declspec(noinline) void __cdecl initialize_recording_events_005086e0() {
    clear_recording_dwords(recording_resource_rows_00b73dfe, recording_resource_dwords);
    recording_word(recording_resource_count_00b850fe) = 0;
}

// Main 00508750..005087DA. Walk backward after a signed test of the wrapped count minus one.
__declspec(noinline) void __cdecl finish_recording_reset_00508750() {
    const auto last = recording_word(recording_resource_count_00b850fe) - 1u;
    if (static_cast<std::int32_t>(last) < 0) return;

    auto row = reinterpret_cast<std::uintptr_t>(recording_resource_rows_00b73dfe) + last * 0x113u;
    auto remaining = last + 1u;
    do {
        const auto kind = recording_half(row + 0x104u);
        if (kind == 0x13u) {
            std::uint8_t complete;
            do {
                const auto resource = recording_word(pointer(row + 0x10au));
                const auto table = recording_word(pointer(resource));
                const auto target = recording_word(pointer(table + 4u));
                complete = reinterpret_cast<std::uint8_t (__thiscall*)(void*)>(target)(pointer(resource));
            } while (complete == 0);
            recording_word(pointer(row + 0x10au)) = 0;
        } else if (kind == 0x14u) {
            const auto resource = recording_word(pointer(row + 0x10au));
            if (resource != 0) {
                const auto table = recording_word(pointer(resource));
                const auto target = recording_word(pointer(table));
                reinterpret_cast<void (__thiscall*)(void*, std::uint32_t)>(target)(pointer(resource), 1);
            }
            recording_word(pointer(row + 0x10au)) = 0;
        }

        const auto allocation = recording_word(pointer(row + 0x106u));
        if (allocation != 0) core::memory_free_005cfccc(pointer(allocation));
        recording_word(pointer(row + 0x106u)) = 0;
        clear_recording_dwords(reinterpret_cast<std::uint8_t*>(row), 0x40u);
        recording_byte(row + 0x112u) = 0;
        recording_word(pointer(row + 0x10eu)) = 0;
        recording_word(pointer(row + 0x100u)) = 0;
        recording_half(row + 0x104u) = 0;
        row -= 0x113u;
    } while (--remaining != 0);
}

// Main 00505700..00505749. Event removal can change the worker pointer before the free.
__declspec(noinline) void __cdecl prepare_recording_reset_00505700() {
    auto* const worker = recording_worker_state_00b71dd0;
    const auto begin = recording_word(worker + 1u);
    if (begin != 0) {
        const auto size = recording_word(worker + 9u);
        remove_recording_events_005084f0(begin, begin + size);
        core::memory_free_005cfccc(pointer(recording_word(worker + 1u)));
    }
    recording_word(worker + 1u) = 0;
    recording_word(worker + 5u) = 0;
    recording_word(worker + 9u) = 0;
    recording_word(worker + 13u) = 0;
    recording_word(worker + 17u) = 0;
}

// Main 005087E0..005087FA. Reset the marker count before clearing its rows.
__declspec(noinline) void __cdecl initialize_recording_reset_005087e0() {
    constexpr auto* count = core::main_zero_state_00761000 + (0x00b85302u - 0x00761000u);
    recording_word(count) = 0;
    clear_recording_dwords(count + sizeof(std::uint32_t), 0x24a0u);
}

// NR2003.exe 005004D0..00500723, 596 original bytes.
__declspec(noinline) std::uint32_t __cdecl initialize_recording_005004d0(std::uint32_t, std::uint32_t) {
    auto* const homes = reinterpret_cast<volatile std::uint32_t*>(
        static_cast<unsigned char*>(__builtin_frame_address(0)) + 8);
    auto size = homes[0];
    void* volatile allocation = nullptr;
    std::uint32_t captured = 0;
    if (size != 0) {
        for (;;) {
            const auto status = menus::mem_allocate_005cfce4(const_cast<void**>(&allocation), size);
            if (status == 0 && *reinterpret_cast<volatile std::uint8_t*>(homes + 1) != 0)
                size = static_cast<std::uint32_t>(static_cast<std::int32_t>(size) >> 2) * 3u;
            captured = reinterpret_cast<std::uintptr_t>(allocation);
            if (captured != 0 || *reinterpret_cast<volatile std::uint8_t*>(homes + 1) == 0 ||
                static_cast<std::int32_t>(size) <= 0x400000) break;
        }
    }
    recording_word(recording_allocation_00b70da8) = 0;
    if (size != 0) {
        recording_word(recording_allocation_00b70da8) = captured;
        if (captured == 0) return 0;
    }
    const auto padding = controller_event_alignment_005ad630(size == 0 ? 0u : captured);
    const auto allocation_base = recording_word(recording_allocation_00b70da8);
    recording_word(recording_allocated_size_00b70dac) = size;
    const auto base = allocation_base + padding;
    size -= padding;
    *static_cast<volatile std::uint32_t*>(&nr::physics::default_model_word_00b70db0) = base;
    recording_word(recording_capacity_00b70db4) = size;
    *static_cast<volatile std::uint32_t*>(&recording_end_address_00b70db8) = base;
    recording_word(recording_oldest_00b70dbc) = 0;
    recording_half(reinterpret_cast<std::uintptr_t>(recording_first_length_00b70dc0)) = 0;
    recording_word(recording_playback_mode_00b715c4) = 0;
    homes[1] = static_cast<std::uint32_t>(task_rate_005f7c50());
    recording_byte(reinterpret_cast<std::uintptr_t>(recording_worker_enabled_00b71de8)) = 1;
    long double step = static_cast<long double>(static_cast<std::int32_t>(homes[1]));
    recording_word(recording_saved_header_00b715c8) = 0;
    recording_word(recording_saved_cursor_00b715cc) = 0;
    recording_byte(reinterpret_cast<std::uintptr_t>(recording_worker_state_00b71dd0)) = 0;
    step = static_cast<long double>(recording_float(&nr::physics::track_one_006e97d8)) / step;
    recording_word(recording_worker_state_00b71dd0 + 1) = 0;
    recording_word(recording_worker_state_00b71dd0 + 5) = 0;
    recording_word(recording_worker_state_00b71dd0 + 9) = 0;
    recording_word(recording_worker_state_00b71dd0 + 13) = 0;
    recording_word(recording_worker_state_00b71dd0 + 17) = 0;
    recording_byte(reinterpret_cast<std::uintptr_t>(recording_worker_state_00b71dd0 + 21)) = 0;
    recording_byte(reinterpret_cast<std::uintptr_t>(recording_reset_pending_00b71de6)) = 1;
    recording_byte(reinterpret_cast<std::uintptr_t>(recording_worker_ready_00b71de7)) = 1;
    recording_byte(reinterpret_cast<std::uintptr_t>(recording_worker_busy_00b71de9)) = 0;
    recording_float(recording_initial_step_00b715c0) = static_cast<float>(step);
    const auto lesson_home = core::file_home_directory_005cfd1a();
    core::format_006c4f81(recording_lesson_directory_00b71dea, recording_lesson_format_00748f5c,
        lesson_home, recording_lesson_name_00748f54);
    const auto exchange_home = core::file_home_directory_005cfd1a();
    core::format_006c4f81(recording_exchange_directory_00b721ee, recording_exchange_format_00748f74,
        exchange_home, recording_exchange_name_00748f64);
    initialize_recording_ranges_00507880();
    initialize_recording_effects_005080a0();
    initialize_recording_events_005086e0();
    initialize_recording_reset_005087e0();
    recording_byte(reinterpret_cast<std::uintptr_t>(recording_configuration_00b8e921)) = 0;
    recording_word(recording_configuration_00b8e921 + 1) = 0x3f800000;
    recording_word(recording_configuration_00b8e921 + 5) = 0x3f800000;
    recording_word(recording_configuration_00b8e921 + 9) = 19;
    const auto selected = core::selected_server_model_0055ab00();
    recording_word(recording_configuration_00b8e921 + 13) = static_cast<std::uint32_t>(selected);
    const auto fresh_base = *static_cast<volatile std::uint32_t*>(&nr::physics::default_model_word_00b70db0);
    recording_half(reinterpret_cast<std::uintptr_t>(recording_configuration_00b8e921 + 22)) = 0;
    recording_word(recording_configuration_00b8e921 + 17) = 1;
    recording_byte(reinterpret_cast<std::uintptr_t>(recording_configuration_00b8e921 + 21)) = 0;
    recording_byte(reinterpret_cast<std::uintptr_t>(recording_configuration_00b8e921 + 24)) = 0;
    recording_byte(reinterpret_cast<std::uintptr_t>(recording_configuration_00b8e921 + 23)) = 1;
    recording_word(recording_record_count_00b8e586) = 0;
    recording_word(recording_cursor_00b8e596) = fresh_base;
    recording_word(recording_stage_00b8e58a) = 0;
    recording_word(recording_header_00b8e58e) = 0;
    recording_word(recording_event_header_00b8e592) = 0;
    *static_cast<volatile std::uint32_t*>(&nr::physics::default_model_enabled_00b8e59a) = 0;
    recording_word(recording_playback_cursor_00b8e59e) = 0;
    recording_word(recording_playback_remaining_00b8e5a2) = 0;
    recording_word(recording_speed_00b8e5aa) = 0;
    recording_byte(reinterpret_cast<std::uintptr_t>(recording_reciprocal_00b8e5ae)) = 0;
    recording_byte(reinterpret_cast<std::uintptr_t>(recording_pending_00b8e5b3)) = 0;
    recording_byte(reinterpret_cast<std::uintptr_t>(recording_marker_skipped_00b8e5b4)) = 0;
    recording_word(recording_marker_cursor_00b8e5b5) = 0;
    recording_word(recording_wrapped_00b8e5b9) = 0;
    recording_word(recording_model_pending_00b8e915) = 0;
    recording_word(recording_selected_model_00b8e919) = static_cast<std::uint32_t>(core::selected_server_model_0055ab00());
    recording_word(recording_reset_words_00e56d08 + 0x1c) = 0xffffffff;
    *static_cast<volatile std::uint8_t*>(&nr::physics::default_model_ready_00b8f15c) = 1;
    initialize_recorded_handlers_005aaef0();
    const auto model_index = core::selected_server_model_0055ab00();
    auto* const model = recorded_model_at_005aa360(static_cast<std::uint32_t>(model_index));
    reinterpret_cast<SessionTransition*>(recording_transition_00b8e5bd)->initialize_00568a20(
        recording_model_head_00e4d4b8, model, 2);
    return 1;
}

// NR2003.exe 00500730..005007C8, 153 original bytes.
__declspec(noinline) void __cdecl shutdown_recording_00500730() {
    reinterpret_cast<SessionTransition*>(recording_transition_00b8e5bd)->destroy_00568c30();
    if (core::in_background_005f8870()) {
        recording_byte(reinterpret_cast<std::uintptr_t>(recording_worker_enabled_00b71de8)) = 0;
        while (recording_byte(reinterpret_cast<std::uintptr_t>(recording_worker_busy_00b71de9)) != 0)
            core::background_sleep_005f7f90();
    }
    notify_recording_observer_00504f30();
    prepare_recording_reset_00505700();
    const auto range_end = *static_cast<volatile std::uint32_t*>(&recording_end_address_00b70db8);
    const auto range_base = *static_cast<volatile std::uint32_t*>(&nr::physics::default_model_word_00b70db0);
    remove_recording_range_00507ae0(range_base, range_end);
    const auto event_end = *static_cast<volatile std::uint32_t*>(&recording_end_address_00b70db8);
    const auto event_base = *static_cast<volatile std::uint32_t*>(&nr::physics::default_model_word_00b70db0);
    remove_recording_events_005084f0(event_base, event_end);
    finish_recording_reset_00508750();
    const auto allocation = recording_word(recording_allocation_00b70da8);
    *static_cast<volatile std::uint8_t*>(&nr::physics::default_model_ready_00b8f15c) = 0;
    recording_word(recording_playback_cursor_00b8e59e) = 0;
    recording_word(recording_playback_remaining_00b8e5a2) = 0;
    recording_word(recording_allocation_00b70da8) = 0;
    recording_byte(reinterpret_cast<std::uintptr_t>(recording_reset_pending_00b71de6)) = 1;
    recording_byte(reinterpret_cast<std::uintptr_t>(recording_worker_state_00b71dd0 + 21)) = 0;
    if (allocation != 0)
        core::memory_free_005cfccc(pointer(allocation));
    if (core::in_background_005f8870())
        recording_byte(reinterpret_cast<std::uintptr_t>(recording_worker_enabled_00b71de8)) = 1;
}

// NR2003.exe 005024A0..00502681, 482 original bytes.
__declspec(noinline) void __cdecl change_recording_playback_005024a0(float, std::uint32_t, std::uint32_t) {
    auto* const homes = reinterpret_cast<volatile std::uint32_t*>(
        static_cast<unsigned char*>(__builtin_frame_address(0)) + 8);
    notify_recording_observer_00504f30();
    const auto mode = *static_cast<volatile std::uint32_t*>(&nr::physics::default_model_enabled_00b8e59a);
    if (mode == 0) {
        if (last_controller_record_00501f20() == 0) return;
        const auto count = recording_word(recording_record_count_00b8e586) - 1u;
        const auto duration = homes[0];
        const auto record = last_controller_record_00501f20();
        seek_recording_backward_00502690(record, count, __builtin_bit_cast(float, duration));
        const auto paused = *reinterpret_cast<volatile std::uint8_t*>(homes + 1);
        recording_word(recording_speed_00b8e5aa) = paused == 0 ? 1u : 0u;
        return;
    }
    if (mode != 1) return;
    bool toggle = homes[2] != 0;
    if (!toggle) toggle = recording_word(recording_playback_mode_00b715c4) != 1;
    if (!toggle) {
        const auto oldest = recording_word(recording_oldest_00b70dbc);
        toggle = oldest == 0 || (recording_byte(oldest + 6u) & 4u) == 0;
    }
    if (toggle) {
        if (recording_byte(reinterpret_cast<std::uintptr_t>(recording_reciprocal_00b8e5ae)) != 0) {
            const auto speed = static_cast<std::int32_t>(recording_word(recording_speed_00b8e5aa));
            recording_byte(reinterpret_cast<std::uintptr_t>(recording_reciprocal_00b8e5ae)) = 0;
            recording_word(recording_speed_00b8e5aa) = speed >= 0 ? 1u : 0xffffffffu;
        } else {
            const auto speed = recording_word(recording_speed_00b8e5aa);
            recording_word(recording_speed_00b8e5aa) = speed == 0 ? 1u : 0u;
        }
        return;
    }
    const auto speed = recording_word(recording_speed_00b8e5aa);
    homes[1] = 0;
    auto* const iterator = const_cast<std::uint32_t*>(homes + 1);
    if (speed != 0) {
        recording_word(recording_speed_00b8e5aa) = 0;
        recording_byte(reinterpret_cast<std::uintptr_t>(recording_reciprocal_00b8e5ae)) = 0;
        while (next_recorded_effect_00508050(iterator) != 0) {
            const auto event = homes[1];
            const auto type = recording_word(pointer(event + 4u));
            if (recording_half(type) == 20)
                menus::restart_voice_state_004ed210(reinterpret_cast<void**>(event + 12u));
        }
        return;
    }
    const auto reciprocal = recording_byte(reinterpret_cast<std::uintptr_t>(recording_configuration_00b8e921 + 21));
    const auto saved_speed = recording_word(recording_configuration_00b8e921 + 17);
    recording_byte(reinterpret_cast<std::uintptr_t>(recording_reciprocal_00b8e5ae)) = reciprocal;
    recording_word(recording_speed_00b8e5aa) = saved_speed;
    while (next_recorded_effect_00508050(iterator) != 0) {
        const auto event = homes[1];
        const auto type = recording_word(pointer(event + 4u));
        if (recording_half(type) != 20) continue;
        const auto child = recording_word(pointer(event + 12u));
        if (child == 0 || recording_word(pointer(child + 8u)) == 0) continue;
        menus::rotate_voice_state_004ed230(reinterpret_cast<void**>(event + 12u));
        const auto fresh_event = homes[1];
        const auto fresh_child = recording_word(pointer(fresh_event + 12u));
        const auto voice = fresh_child == 0 ? 0u : recording_word(pointer(fresh_child + 8u));
        const long double rate = recorded_voice_rate_004ed0a0(pointer(voice));
        const auto ratio_event = homes[1];
        recording_float(const_cast<std::uint32_t*>(homes + 2)) = static_cast<float>(rate);
        const auto recorded = recording_float(pointer(ratio_event + 8u));
        const auto zero = recording_float(&nr::physics::track_zero_006ea454);
        if (!(static_cast<long double>(recorded) > static_cast<long double>(zero))) continue;
        const auto measured = recording_float(const_cast<std::uint32_t*>(homes + 2));
        const auto fresh_zero = recording_float(&nr::physics::track_zero_006ea454);
        if (!(static_cast<long double>(measured) > static_cast<long double>(fresh_zero))) continue;
        const auto numerator = recording_float(pointer(ratio_event + 8u));
        const auto denominator = recording_float(const_cast<std::uint32_t*>(homes + 2));
        const long double ratio = static_cast<long double>(numerator) / static_cast<long double>(denominator);
        const auto nested = recording_word(pointer(ratio_event + 12u));
        recording_float(const_cast<std::uint32_t*>(homes + 2)) = static_cast<float>(ratio);
        const auto receiver = nested == 0 ? 0u : recording_word(pointer(nested + 8u));
        const auto argument = homes[2];
        // Keep the ABI-home read before the virtual-target reads.
        __atomic_signal_fence(__ATOMIC_SEQ_CST);
        const auto table = recording_word(pointer(receiver));
        const auto target = recording_word(pointer(table + 24u));
        reinterpret_cast<void (__thiscall*)(void*, std::uint32_t)>(target)(pointer(receiver), argument);
    }
}

namespace {
constexpr auto* replay_reciprocal_countdown =
    core::main_zero_state_00761000 + (0x00b8e5afu - 0x00761000u);

bool seek_replay_from_latest() {
    if (last_controller_record_00501f20() == 0) return false;
    const auto index = recording_word(recording_record_count_00b8e586) - 1u;
    const auto record = last_controller_record_00501f20();
    seek_recording_backward_00502690(record, index, 0.0f); // 006F3FC0 holds binary32 +0.
    return true;
}

void accelerate_replay(bool forward) {
    notify_recording_observer_00504f30();
    const auto active = recording_word(&nr::physics::default_model_enabled_00b8e59a);
    auto& speed_word = recording_word(recording_speed_00b8e5aa);
    const auto initial = forward ? 2u : 0xffffffffu;
    if (active == 0) {
        if (seek_replay_from_latest()) speed_word = initial;
        return;
    }
    if (active != 1) return;

    const auto speed = static_cast<std::int32_t>(speed_word);
    if (forward ? speed <= 0 : speed >= 0)
        speed_word = initial;
    else if (forward ? speed < 16 : speed > -16)
        speed_word = static_cast<std::uint32_t>(speed + (forward ? 1 : -1));
    recording_byte(reinterpret_cast<std::uintptr_t>(recording_reciprocal_00b8e5ae)) = 0;
}
}

// NR2003.exe 005029A0..00502A42.
__declspec(noinline) void __cdecl slow_replay_005029a0() {
    notify_recording_observer_00504f30();
    const auto active = recording_word(&nr::physics::default_model_enabled_00b8e59a);
    auto& reciprocal = recording_byte(reinterpret_cast<std::uintptr_t>(recording_reciprocal_00b8e5ae));
    if (active == 0) {
        if (!seek_replay_from_latest()) return;
        reciprocal = 1;
        recording_word(replay_reciprocal_countdown) = 0;
        return;
    }
    if (active != 1) return;

    const bool was_reciprocal = reciprocal != 0;
    auto& speed_word = recording_word(recording_speed_00b8e5aa);
    const auto speed = static_cast<std::int32_t>(speed_word);
    if (!was_reciprocal) {
        reciprocal = 1;
        recording_word(replay_reciprocal_countdown) = 0;
        speed_word = speed < 0 ? 0xffffffffu : 1u;
    } else if (speed < 0) {
        if (speed > -16) speed_word = static_cast<std::uint32_t>(speed - 1);
    } else if (speed < 16) {
        speed_word = static_cast<std::uint32_t>(speed + 1);
    }
}

// NR2003.exe 00502A50..00502AC2 and 00502AD0..00502B42.
__declspec(noinline) void __cdecl accelerate_replay_forward_00502a50() {
    accelerate_replay(true);
}

__declspec(noinline) void __cdecl accelerate_replay_reverse_00502ad0() {
    accelerate_replay(false);
}


// NR2003.exe 00508020..0050804A, 43 native bytes. Only the AL result is contracted.
__declspec(noinline) std::uint8_t __cdecl next_recorded_effect_slot_00508020(std::uint32_t* cursor) {
    const auto previous = recording_word(cursor);
    const auto first = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(recording_effects_00b85102));
    if (previous == 0) {
        recording_word(cursor) = first;
        return 1;
    }
    const auto next = previous + 16u;
    recording_word(cursor) = next;
    if (next < first + 0x200u) return 1;
    recording_word(cursor) = 0;
    return 0;
}

// NR2003.exe 005086B0..005086DC, 45 native bytes. Preserve both distinct reload rules.
__declspec(noinline) std::uint8_t __cdecl next_recorded_resource_005086b0(std::uint32_t* cursor) {
    const auto current = recording_word(cursor);
    if (current == 0) {
        recording_word(cursor) = recording_word(recording_resource_head_00b725f2);
        return static_cast<std::uint8_t>(recording_word(cursor) != 0);
    }
    const auto next = recording_word(reinterpret_cast<void*>(current + 16u));
    const auto present = static_cast<std::uint8_t>(next != 0);
    recording_word(cursor) = next;
    return present;
}

// NR2003.exe 00508050..00508090, 65 original bytes; only AL is defined.
__declspec(noinline) std::uint8_t __cdecl next_recorded_effect_00508050(std::uint32_t* output) {
    auto current = recording_word(output);
    const auto first = reinterpret_cast<std::uintptr_t>(recording_effects_00b85102);
    const auto limit = first + 0x200u;
    if (current == 0) {
        recording_word(output) = first;
    } else {
        current += 16u;
        recording_word(output) = current;
        if (current >= limit) {
            recording_word(output) = 0;
            return 0;
        }
    }
    for (;;) {
        current = recording_word(output);
        if (recording_word(pointer(current + 4u)) != 0) return 1;
        current += 16u;
        recording_word(output) = current;
        if (current >= limit) {
            recording_word(output) = 0;
            return 0;
        }
    }
}

// NR2003.exe 00507770..005077EA; jump table at 005077EC.
__declspec(noinline) long double __cdecl recorded_effect_duration_00507770(
    std::uint32_t kind, const void* payload) {
    const auto* const bytes = static_cast<const std::uint8_t*>(payload);
    switch (static_cast<std::uint16_t>(kind)) {
    case 0x13:
    case 0x15:
        return recording_float(bytes + 4);
    case 0x14: {
        std::uint32_t resource = 0;
        const auto header = reinterpret_cast<std::uintptr_t>(payload) - 4u;
        if (find_recorded_resource_00508600(&resource, header) != 0) {
            const auto voice = recording_word(pointer(resource + 8u));
            if (voice != 0) return recorded_voice_rate_004ed0a0(pointer(voice));
        }
        break;
    }
    case 0x19:
        if (recording_byte(reinterpret_cast<std::uintptr_t>(payload) + 4u) & 0xfeu) break;
        [[fallthrough]];
    case 0x16:
    case 0x1c:
        return recording_float(payload);
    }
    return recording_float(&nr::physics::track_zero_006ea454);
}

// NR2003.exe 004ED0A0..004ED0B5, 22 original bytes; extended ST0 result.
__declspec(noinline) long double __fastcall recorded_voice_rate_004ed0a0(void* voice) {
    const auto table = recording_word(voice);
    const auto target = recording_word(pointer(table + 8u));
    const auto value = reinterpret_cast<std::int32_t (__thiscall*)(void*)>(target)(voice);
    const long double extended = static_cast<long double>(value);
    const auto scale_bits = *static_cast<const volatile std::uint32_t*>(&menus::audio_relative_rate_scale_006f39f0);
    const auto scale = __builtin_bit_cast(float, scale_bits);
    return extended * static_cast<long double>(scale);
}
}

namespace nr2003::menus {
// NR2003.exe 004ED210..004ED22E, 31 original bytes.
__declspec(noinline) void __fastcall restart_voice_state_004ed210(void** holder) {
    const auto voice = network::recording_word(holder);
    if (voice == 0) return;
    const auto previous = network::recording_byte(voice + 0x155u);
    network::recording_byte(voice + 0x155u) = 1;
    network::recording_byte(voice + 0x156u) = previous == 0 ? 1 : 0;
}
}

namespace nr2003::network {
// NR2003.exe 00583090..005830C1, 50 bytes. Registered kind5 begin, two cdecl words.
__declspec(noinline) void __cdecl recording_callback_00583090(std::uint32_t, std::uint32_t) {
    auto* homes = reinterpret_cast<volatile std::uint32_t*>(
        static_cast<unsigned char*>(__builtin_frame_address(0)) + 8);
    const long double step = static_cast<long double>(recording_float(homes + 1));
    const long double zero = static_cast<long double>(recording_float(&nr::physics::track_zero_006ea454));
    recording_byte(reinterpret_cast<std::uintptr_t>(recording_copy_direction_0075012f)) = step > zero ? 1 : 0;
    recording_word(recording_copy_length_00d7735c) = 0;
}

// NR2003.exe 005830D0..00583117, 72 bytes. Four words; count then pointer are read after direction writes.
__declspec(noinline) void __cdecl recording_callback_005830d0(std::uint32_t, std::uint32_t, void*, std::uint32_t) {
    auto* homes = reinterpret_cast<volatile std::uint32_t*>(
        static_cast<unsigned char*>(__builtin_frame_address(0)) + 8);
    const long double step = static_cast<long double>(recording_float(homes + 3));
    const long double zero = static_cast<long double>(recording_float(&nr::physics::track_zero_006ea454));
    const bool forward = step > zero;
    __atomic_signal_fence(__ATOMIC_SEQ_CST);
    const auto direction = reinterpret_cast<std::uintptr_t>(recording_copy_direction_0075012f);
    recording_byte(direction) = 1;
    if (!forward) recording_byte(direction) = 0;
    const auto length = homes[1];
    auto source = homes[2];
    auto destination = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(recording_copy_destination_00d68fd8));
    for (std::uint32_t index = 0; index != (length >> 2u); ++index) {
        recording_word(pointer(destination)) = recording_word(pointer(source));
        source += 4u;
        destination += 4u;
    }
    for (std::uint32_t index = 0; index != (length & 3u); ++index) {
        recording_byte(destination) = recording_byte(source);
        ++source;
        ++destination;
    }
    recording_word(recording_copy_length_00d7735c) = length;
}
}

namespace nr2003::network {
// NR2003.exe 00508870..00508924, 181 bytes. Drain kind 22 before sampling the public payload home.
__declspec(noinline) void __cdecl recording_callback_00508870(std::uint32_t, std::uint32_t, void*, std::uint32_t) {
    auto* homes = reinterpret_cast<volatile std::uint32_t*>(
        static_cast<unsigned char*>(__builtin_frame_address(0)) + 8);
    std::uint32_t cursor = 0;
    while (find_recorded_effect_kind_00507b90(&cursor, 22) != 0)
        release_recorded_effect_reference_00507b40(pointer(recording_word(&cursor)));
    const auto record_cursor = recording_word(recording_playback_cursor_00b8e59e);
    const auto payload = homes[2];
    // Keep same-unit optimization from eliding the provider's incoming argument packet.
    decltype(&insert_recorded_effect_00507900) volatile insert = &insert_recorded_effect_00507900;
    if (insert(record_cursor, pointer(payload - 4u), 0) == 0) return;
    const long double step = static_cast<long double>(recording_float(homes + 3));
    const long double zero = static_cast<long double>(recording_float(&nr::physics::track_zero_006ea454));
    const bool forward = step > zero;
    __atomic_signal_fence(__ATOMIC_SEQ_CST);
    if (forward) {
        const auto flags = recording_byte(payload + 4u);
        recording_word(recording_configuration_00b8e921 + 1u) = (flags & 1u) != 0 ? 0x3f800000u : 0u;
        return;
    }
    const long double reverse_step = static_cast<long double>(recording_float(homes + 3));
    const long double reverse_zero = static_cast<long double>(recording_float(&nr::physics::track_zero_006ea454));
    const bool reverse = reverse_step < reverse_zero;
    __atomic_signal_fence(__ATOMIC_SEQ_CST);
    if (reverse && recording_byte(reinterpret_cast<std::uintptr_t>(recording_reset_pending_00b71de6)) != 0) {
        const auto flags = recording_byte(payload + 4u);
        recording_word(recording_configuration_00b8e921 + 1u) = 0;
        if ((flags & 2u) == 0) recording_word(recording_configuration_00b8e921 + 1u) = 0x3f800000u;
    }
}

// NR2003.exe 00508A10..00508AB5, 166 bytes. Each payload BYTE follows the previous state store.
__declspec(noinline) void __cdecl recording_callback_00508a10(std::uint32_t, std::uint32_t, void*, std::uint32_t) {
    auto* homes = reinterpret_cast<volatile std::uint32_t*>(
        static_cast<unsigned char*>(__builtin_frame_address(0)) + 8);
    std::uint32_t cursor = 0;
    while (find_recorded_effect_kind_00507b90(&cursor, 25) != 0)
        release_recorded_effect_reference_00507b40(pointer(recording_word(&cursor)));
    const auto record_cursor = recording_word(recording_playback_cursor_00b8e59e);
    const auto payload = homes[2];
    decltype(&insert_recorded_effect_00507900) volatile insert = &insert_recorded_effect_00507900;
    if (insert(record_cursor, pointer(payload - 4u), 0) == 0) return;
    const long double step = static_cast<long double>(recording_float(homes + 3));
    const long double zero = static_cast<long double>(recording_float(&nr::physics::track_zero_006ea454));
    const bool forward = step >= zero;
    __atomic_signal_fence(__ATOMIC_SEQ_CST);
    if (!forward || recording_word(recording_speed_00b8e5aa) == 0) return;
    recording_word(recording_speed_00b8e5aa) = recording_byte(payload + 4u) >> 1u;
    recording_byte(reinterpret_cast<std::uintptr_t>(recording_reciprocal_00b8e5ae)) = recording_byte(payload + 4u) & 1u;
    recording_word(recording_configuration_00b8e921 + 0x11u) = recording_byte(payload + 4u) >> 1u;
    recording_byte(reinterpret_cast<std::uintptr_t>(recording_configuration_00b8e921) + 0x15u) = recording_byte(payload + 4u) & 1u;
}

// NR2003.exe 00508AE0..00508B3D, 94 bytes. Insertion failure does not suppress this state update.
__declspec(noinline) void __cdecl recording_callback_00508ae0(std::uint32_t, std::uint32_t, void*, std::uint32_t) {
    auto* homes = reinterpret_cast<volatile std::uint32_t*>(
        static_cast<unsigned char*>(__builtin_frame_address(0)) + 8);
    const auto record_cursor = recording_word(recording_playback_cursor_00b8e59e);
    const auto payload = homes[2];
    decltype(&insert_recorded_effect_00507900) volatile insert = &insert_recorded_effect_00507900;
    (void)insert(record_cursor, pointer(payload - 4u), 0);
    const long double step = static_cast<long double>(recording_float(homes + 3));
    const long double zero = static_cast<long double>(recording_float(&nr::physics::track_zero_006ea454));
    const bool forward = step >= zero;
    __atomic_signal_fence(__ATOMIC_SEQ_CST);
    std::uint8_t enabled;
    if (forward) {
        enabled = recording_byte(payload + 1u) != 0 ? 1 : 0;
    } else {
        if (recording_byte(reinterpret_cast<std::uintptr_t>(recording_reset_pending_00b71de6)) == 0) return;
        enabled = recording_byte(payload + 2u) != 0 ? 1 : 0;
    }
    const auto index = recording_byte(payload);
    recording_byte(reinterpret_cast<std::uintptr_t>(recording_configuration_00b8e921) + 0x16u + index) = enabled;
}

// NR2003.exe 00508B40..00508BDA, 155 bytes. The second signalling comparison samples both operands again.
__declspec(noinline) void __cdecl recording_callback_00508b40(std::uint32_t, std::uint32_t, void*, std::uint32_t) {
    auto* homes = reinterpret_cast<volatile std::uint32_t*>(
        static_cast<unsigned char*>(__builtin_frame_address(0)) + 8);
    std::uint32_t cursor = 0;
    while (find_recorded_effect_kind_00507b90(&cursor, 28) != 0)
        release_recorded_effect_reference_00507b40(pointer(recording_word(&cursor)));
    const auto record_cursor = recording_word(recording_playback_cursor_00b8e59e);
    const auto payload = homes[2];
    decltype(&insert_recorded_effect_00507900) volatile insert = &insert_recorded_effect_00507900;
    if (insert(record_cursor, pointer(payload - 4u), 0) == 0) return;
    const long double step = static_cast<long double>(recording_float(homes + 3));
    const long double zero = static_cast<long double>(recording_float(&nr::physics::track_zero_006ea454));
    const bool forward = step > zero;
    __atomic_signal_fence(__ATOMIC_SEQ_CST);
    if (forward) {
        recording_word(recording_configuration_00b8e921 + 5u) = recording_word(pointer(payload + 8u));
        return;
    }
    const long double reverse_step = static_cast<long double>(recording_float(homes + 3));
    const long double reverse_zero = static_cast<long double>(recording_float(&nr::physics::track_zero_006ea454));
    const bool reverse = reverse_step < reverse_zero;
    __atomic_signal_fence(__ATOMIC_SEQ_CST);
    if (reverse && recording_byte(reinterpret_cast<std::uintptr_t>(recording_reset_pending_00b71de6)) != 0)
        recording_word(recording_configuration_00b8e921 + 5u) = recording_word(pointer(payload + 4u));
}
}

namespace nr2003::network {
// NR2003.exe 00507900..00507A81, 386 bytes. The incoming homes also hold the real finder/factory state.
__declspec(noinline) std::uint32_t __cdecl insert_recorded_effect_00507900(std::uint32_t, void*, std::uint32_t) {
    auto* homes = reinterpret_cast<std::uint32_t*>(
        static_cast<unsigned char*>(__builtin_frame_address(0)) + 8);
    std::uint32_t cursor = 0;
    std::uint32_t free_slot = 0;
    if (next_recorded_effect_slot_00508020(&cursor) == 0) return 0;
    const auto descriptor = recording_word(homes + 1);
    do {
        const auto slot = recording_word(&cursor);
        const auto previous = recording_word(pointer(slot + 4u));
        if (previous == 0) {
            if (free_slot == 0) free_slot = slot;
        } else if (previous == descriptor) {
            return 1;
        }
    } while (next_recorded_effect_slot_00508020(&cursor) != 0);
    if (free_slot == 0) return 0;
    const auto record_cursor = recording_word(homes);
    const auto scale_bits = recording_word(homes + 2);
    recording_word(pointer(free_slot)) = record_cursor;
    recording_word(pointer(free_slot + 4u)) = descriptor;
    recording_word(pointer(free_slot + 8u)) = scale_bits;
    if (recording_half(descriptor) != 0x14u) return 1;
    if (recording_byte(reinterpret_cast<std::uintptr_t>(recording_pending_00b8e5b3)) != 0) return 1;
    recording_word(homes + 1) = 0;
    if (find_recorded_resource_00508600(homes + 1, descriptor) == 0) return 1;
    const auto resource = recording_word(homes + 1);
    const auto source = recording_word(pointer(resource + 8u));
    auto** returned = nr2003::menus::create_menu_voice_holder_004ed0d0(
        reinterpret_cast<void**>(homes), pointer(resource), source, 0, 3, 0, 0x3f800000u, 0, 0,
        static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(&complete_recorded_effect_reference_00507a90)), free_slot, 0);
    const auto holder = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(returned));
    const auto previous = recording_word(pointer(free_slot + 12u));
    if (previous != recording_word(pointer(holder))) {
        if (previous != 0) {
            const auto count = recording_word(pointer(previous + 4u)) - 1u;
            recording_word(pointer(previous + 4u)) = count;
            if (count == 0) {
                const auto table = recording_word(pointer(previous));
                const auto target = recording_word(pointer(table));
                reinterpret_cast<void (__thiscall*)(void*, std::uint32_t)>(target)(pointer(previous), 1);
            }
        }
        const auto replacement = recording_word(pointer(holder));
        recording_word(pointer(free_slot + 12u)) = replacement;
        if (replacement != 0)
            recording_word(pointer(replacement + 4u)) = recording_word(pointer(replacement + 4u)) + 1u;
    }
    release_session_object_holder_004ed160(reinterpret_cast<void**>(homes));
    const auto channel_voice = recording_word(pointer(free_slot + 12u));
    if (channel_voice != 0) {
        const auto channel = *static_cast<const volatile std::int32_t*>(&nr2003::menus::audio_channel_handle_00c01504);
        recording_word(pointer(channel_voice + 0x38u)) = static_cast<std::uint32_t>(channel);
    }
    const auto fresh_resource = recording_word(homes + 1);
    const auto rate_source = recording_word(pointer(fresh_resource + 8u));
    const long double rate = recorded_voice_rate_004ed0a0(pointer(rate_source));
    recording_float(homes) = static_cast<float>(rate);
    const long double scale = static_cast<long double>(recording_float(homes + 2));
    const long double zero = static_cast<long double>(recording_float(&nr::physics::track_zero_006ea454));
    if (!(scale > zero)) return 1;
    const long double rounded_rate = static_cast<long double>(recording_float(homes));
    const long double fresh_zero = static_cast<long double>(recording_float(&nr::physics::track_zero_006ea454));
    if (!(rounded_rate > fresh_zero)) return 1;
    const long double numerator = static_cast<long double>(recording_float(homes + 2));
    const long double denominator = static_cast<long double>(recording_float(homes));
    const long double ratio = numerator / denominator;
    const auto voice = recording_word(pointer(free_slot + 12u));
    recording_float(homes + 2) = static_cast<float>(ratio);
    const auto receiver = voice == 0 ? 0u : recording_word(pointer(voice + 8u));
    const auto adjusted_bits = recording_word(homes + 2);
    const auto table = recording_word(pointer(receiver));
    const auto target = recording_word(pointer(table + 0x18u));
    reinterpret_cast<void (__thiscall*)(void*, std::uint32_t)>(target)(pointer(receiver), adjusted_bits);
    return 1;
}
}

namespace nr2003::network {
// NR2003.exe 00508930..00508994, 101 bytes. Insertion failure does not suppress camera selection.
__declspec(noinline) void __cdecl recording_callback_00508930(std::uint32_t, std::uint32_t, void*, std::uint32_t) {
    auto* homes = reinterpret_cast<volatile std::uint32_t*>(
        static_cast<unsigned char*>(__builtin_frame_address(0)) + 8);
    const auto record_cursor = recording_word(recording_playback_cursor_00b8e59e);
    const auto payload = homes[2];
    decltype(&insert_recorded_effect_00507900) volatile insert = &insert_recorded_effect_00507900;
    (void)insert(record_cursor, pointer(payload - 4u), 0);
    const long double step = static_cast<long double>(recording_float(homes + 3));
    const long double zero = static_cast<long double>(recording_float(&nr::physics::track_zero_006ea454));
    const bool forward = step >= zero;
    __atomic_signal_fence(__ATOMIC_SEQ_CST);
    std::uint8_t selected;
    if (forward) {
        selected = recording_byte(payload);
    } else {
        if (recording_byte(reinterpret_cast<std::uintptr_t>(recording_reset_pending_00b71de6)) == 0) return;
        selected = recording_byte(payload + 1u);
    }
    auto* transition = recording_transition_00503470();
    transition->set_linked_00568d10(selected, 0, 0.0f);
}

// NR2003.exe 005089A0..00508A0F, 112 bytes. Only FF skips the signed model lookup.
__declspec(noinline) void __cdecl recording_callback_005089a0(std::uint32_t, std::uint32_t, void*, std::uint32_t) {
    auto* homes = reinterpret_cast<volatile std::uint32_t*>(
        static_cast<unsigned char*>(__builtin_frame_address(0)) + 8);
    const auto record_cursor = recording_word(recording_playback_cursor_00b8e59e);
    const auto payload = homes[2];
    decltype(&insert_recorded_effect_00507900) volatile insert = &insert_recorded_effect_00507900;
    (void)insert(record_cursor, pointer(payload - 4u), 0);
    const long double step = static_cast<long double>(recording_float(homes + 3));
    const long double zero = static_cast<long double>(recording_float(&nr::physics::track_zero_006ea454));
    const bool forward = step >= zero;
    __atomic_signal_fence(__ATOMIC_SEQ_CST);
    std::uint8_t selected;
    if (forward) {
        selected = recording_byte(payload);
    } else {
        if (recording_byte(reinterpret_cast<std::uintptr_t>(recording_reset_pending_00b71de6)) == 0) return;
        selected = recording_byte(payload + 1u);
    }
    void* model = nullptr;
    if (selected != 0xffu)
        model = recorded_model_at_005aa360(
            static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int8_t>(selected))));
    auto* transition = recording_transition_00503470();
    const auto state = recording_word(reinterpret_cast<std::uint8_t*>(transition) + 4u);
    transition->set_00568e20(state, 0, 0.0f, model);
}
}

namespace nr2003::network {
// NR2003.exe 005B5150..005B51A7, 88 bytes. INT_MIN cutoff retains the native nonterminating scan.
__declspec(noinline) void __thiscall RecordingHistoryBankView::trim_recording_history_005b5150(std::uint32_t) {
    const auto bank = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(this));
    auto* homes = reinterpret_cast<volatile std::uint32_t*>(
        static_cast<unsigned char*>(__builtin_frame_address(0)) + 8);
    auto index = (recording_word(pointer(bank)) - 1u) & 1023u;
    const auto threshold = homes[0];
    while (static_cast<std::int32_t>(recording_word(pointer(bank + index * 35u + 39u)))
            >= static_cast<std::int32_t>(threshold)) {
        recording_word(pointer(bank + index * 35u + 39u)) = 0x80000000u;
        index = (index - 1u) & 1023u;
    }
    recording_word(pointer(bank)) = (index + 1u) & 1023u;
}

// NR2003.exe 005B50F0..005B5148, 89 bytes. Keep forward DWORD, WORD, BYTE copies and live index reads.
__declspec(noinline) void __thiscall RecordingHistoryBankView::append_recording_history_005b50f0(const void*) {
    const auto bank = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(this));
    auto* homes = reinterpret_cast<volatile std::uint32_t*>(
        static_cast<unsigned char*>(__builtin_frame_address(0)) + 8);
    const auto input = homes[0];
    const auto destination = bank + recording_word(pointer(bank)) * 35u + 8u;
    for (std::uint32_t offset = 0; offset != 32u; offset += 4u)
        recording_word(pointer(destination + offset)) = recording_word(pointer(input + offset));
    recording_half(destination + 32u) = recording_half(input + 32u);
    recording_byte(destination + 34u) = recording_byte(input + 34u);
    const auto next = (recording_word(pointer(bank)) + 1u) & 1023u;
    const auto oldest = recording_word(pointer(bank + 4u));
    recording_word(pointer(bank)) = next;
    if (next == oldest) recording_word(pointer(bank + 4u)) = (oldest + 1u) & 1023u;
    recording_word(pointer(bank + next * 35u + 39u)) = 0x80000000u;
}

// NR2003.exe 005B5760..005B57F1, 146 bytes. The unsigned length subtraction has no minimum guard.
__declspec(noinline) void __cdecl recording_callback_005b5760(std::uint32_t, std::uint32_t, void*, std::uint32_t) {
    auto* homes = reinterpret_cast<volatile std::uint32_t*>(
        static_cast<unsigned char*>(__builtin_frame_address(0)) + 8);
    auto payload = homes[2];
    if (payload == 0) return;
    const auto bytes = homes[1] - 4u;
    const auto count = bytes / 35u;
    if (bytes % 35u != 0) return;
    const long double time = static_cast<long double>(recording_float(homes + 3));
    const long double zero = static_cast<long double>(recording_float(&nr::physics::track_zero_006ea454));
    const bool reverse = time < zero;
    __atomic_signal_fence(__ATOMIC_SEQ_CST);
    const auto tick = recording_word(pointer(payload));
    auto* bank = reinterpret_cast<RecordingHistoryBankView*>(recording_history_bank_00e8d190);
    decltype(&RecordingHistoryBankView::trim_recording_history_005b5150) volatile trim =
        &RecordingHistoryBankView::trim_recording_history_005b5150;
    decltype(&RecordingHistoryBankView::append_recording_history_005b50f0) volatile append =
        &RecordingHistoryBankView::append_recording_history_005b50f0;
    if (reverse) {
        const auto previous = recording_word(recording_history_tick_007522bc);
        recording_word(recording_history_trim_tick_00eab1c8) = previous;
        (bank->*trim)(previous + 1u);
    } else {
        recording_word(recording_history_trim_tick_00eab1c8) = tick;
        (bank->*trim)(tick);
        payload += 4u;
        if (static_cast<std::int32_t>(count) > 0) {
            auto remaining = count;
            do {
                (bank->*append)(pointer(payload));
                payload += 35u;
            } while (--remaining != 0);
        }
    }
    recording_word(recording_history_tick_007522bc) = tick;
    recording_word(recording_history_tick_007522b0) = tick;
}
}
