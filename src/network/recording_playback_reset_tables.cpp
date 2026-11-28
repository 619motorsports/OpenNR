#include "recording_playback_reset.h"
#include "recording_handler_startup.h"
#include "core/background_configuration_file.h"
#include "core/game_server_session_transition.h"
#include "core/vehicle_state_startup.h"
#include "physics/model_initialize.h"
#include "physics/track_model_resources.h"

namespace nr2003::network {
// Main 00524E40..00524EB7. Clear the live model rows and the 48 fixed pairs.
void __cdecl recording_callback_00524e40(std::uint32_t, std::uint32_t) {
    constexpr std::uint32_t stride = 0x34;
    const auto rows = reinterpret_cast<std::uintptr_t>(recording_frame_rows_00bcf868);
    for (std::int32_t i = 0; i < nr::physics::track_model_group_count_0040ecf0(); ++i) {
        auto* const row = reinterpret_cast<void*>(rows + static_cast<std::uint32_t>(i) * stride);
        set_recorded_frame_row_00523de0(row, nullptr, nullptr, 0, 0, 0, 0, 0, 0, static_cast<std::uint32_t>(i));
    }
    auto cursor = rows + 0x240u;
    const auto end = cursor + 48u * 2u * stride;
    while (cursor != end) {
        for (unsigned i = 0; i != 2; ++i) {
            const auto selector = recording_word(core::auxiliary_group_selectors_0074ba58 + i);
            set_recorded_frame_row_00523de0(reinterpret_cast<void*>(cursor),
                nullptr, nullptr, 0, 0, 0, 0, 0, 0, selector);
            cursor += stride;
        }
    }
}

// NR2003.exe 005AB4E0..005AB4E7: the existing descriptor view aliases byte 00E73498.
void __cdecl recording_callback_005ab4e0(std::uint32_t) {
    recording_byte(reinterpret_cast<std::uintptr_t>(recording_descriptor_00e73430) + 0x68u) = 0;
}

// NR2003.exe 005AC070..005AC077: a separate byte, not a DWORD state field.
void __cdecl recording_callback_005ac070(std::uint32_t) {
    recording_byte(reinterpret_cast<std::uintptr_t>(recording_descriptor_00e73430) + 0x69u) = 0;
}

// NR2003.exe 005ABF80..005ABF90: twelve ordered DWORD clears, not an inferred array extent.
void __cdecl recording_callback_005abf80(std::uint32_t, std::uint32_t) {
    auto* seen = recording_descriptor_00e7336c + 0x18u;
    for (std::uint32_t index = 0; index != 12; ++index)
        recording_word(seen + index * 4u) = 0;
}

// NR2003.exe 00508800 is genuinely C3; this registered reset callback has no effect.
void __cdecl recording_callback_00508800(std::uint32_t) {}
// NR2003.exe 005AC9C0..005AC9D8: retain both original model-provider calls.
void __cdecl recording_callback_005ac9c0(std::uint32_t, std::uint32_t) {
    const auto index = static_cast<std::uint32_t>(core::selected_server_model_0055ab00());
    auto* model = static_cast<std::uint8_t*>(recorded_model_at_005aa360(index));
    recording_word(model + 0x15acu) = 0;
}

// NR2003.exe 005ACA20..005ACA48: packed DWORDs, in native store order.
void __cdecl recording_callback_005aca20(std::uint32_t, std::uint32_t) {
    const auto index = static_cast<std::uint32_t>(core::selected_server_model_0055ab00());
    auto* model = static_cast<std::uint8_t*>(recorded_model_at_005aa360(index));
    recording_word(model + 0x11cbu) = 0;
    recording_word(model + 0x11cfu) = 0;
    recording_word(model + 0x11d3u) = 0;
    recording_word(model + 0x11d7u) = 0;
}

// NR2003.exe 005ACFC0..005ACFD1: the index DWORD precedes the distinct initialization byte.
void __cdecl recording_callback_005acfc0(std::uint32_t, std::uint32_t) {
    recording_word(recording_descriptor_00e73430 + 0x6cu) = 5;
    recording_byte(reinterpret_cast<std::uintptr_t>(recording_descriptor_00e73430) + 0x70u) = 1;
}
// NR2003.exe 005AC020..005AC065: each seen/link test remains fresh across the initializer.
void __cdecl recording_callback_005ac020(std::uint32_t, std::uint32_t) {
    auto* link = recording_models_00e0c238 + 4u;
    auto* auxiliary = recording_auxiliary_00e4d4c8;
    const auto seen = reinterpret_cast<std::uintptr_t>(recording_descriptor_00e7336c) + 0x18u;
    for (std::uint32_t index = 0; index != 48; ++index) {
        if (recording_byte(seen + index) == 0 && recording_word(link) != 0) {
            nr::physics::initialize_model_aux_0059fa90(auxiliary);
            recording_word(auxiliary + 0x270u) = index;
        }
        link += 0x15b8u;
        auxiliary += 0x32cu;
    }
}

// NR2003.exe 005ACED0..005ACF05: capture the pending DWORD once, clear it only after all 48 calls.
void __cdecl recording_callback_005aced0(std::uint32_t, std::uint32_t) {
    const auto pending = recording_word(recording_descriptor_00e73430 + 0x74u);
    if (pending != 0) {
        auto* auxiliary = recording_auxiliary_00e4d4c8;
        for (std::uint32_t index = 0; index != 48; ++index) {
            reinterpret_cast<core::ServerSessionAuxiliary*>(auxiliary)->shift_ticks_005a0b20(pending);
            auxiliary += 0x32cu;
        }
        recording_word(recording_descriptor_00e73430 + 0x74u) = 0;
    }
}

// NR2003.exe 005ACE70..005ACEC8: the two later payload indices remain fresh.
void __cdecl recording_callback_005ace70(std::uint32_t, std::uint32_t, void* input, std::uint32_t) {
    auto* payload = static_cast<std::uint8_t*>(input);
    const auto first_index = recording_word(payload + 4u) & 127u;
    auto* model = static_cast<std::uint8_t*>(recorded_model_at_005aa360(first_index));
    auto* state = model + 0x1493u;
    reinterpret_cast<core::ServerSessionPacket*>(state)->copy_0054b3e0(payload);
    const auto cache_index = recording_word(payload + 4u) & 127u;
    const auto seen = reinterpret_cast<std::uintptr_t>(recording_descriptor_00e73430) + 0x34u;
    if (recording_byte(seen + cache_index) == 0) {
        auto* cached = recording_handler_table_00e6fab8 + 0x2408u + cache_index * 104u;
        for (std::uint32_t offset = 0; offset != 104; offset += 4)
            recording_word(cached + offset) = recording_word(state + offset);
        const auto mark_index = recording_word(payload + 4u) & 127u;
        recording_byte(seen + mark_index) = 1;
    }
}



void __cdecl reset_recorded_handlers_005ab420() {
    using Callback = void (__cdecl*)(std::uint32_t);
    for (std::uint32_t index = 0; index != 256; ++index) {
        const auto target = recording_word(recording_handlers_00e6fac0 + index * 36u + 8u);
        if (target != 0) reinterpret_cast<Callback>(target)(index);
    }
}

void __cdecl release_recorded_handlers_005ab4b0() {
    using Callback = void (__cdecl*)(std::uint32_t);
    for (std::uint32_t index = 0; index != 256; ++index) {
        const auto target = recording_word(recording_handlers_00e6fac0 + index * 36u + 24u);
        if (target != 0) reinterpret_cast<Callback>(target)(index);
    }
}

void __cdecl reset_recorded_lists_005aa6b0() {
    recording_word(recording_reset_words_00e56d08 + 8u) = 0xffffffffu;
    recording_word(recording_reset_words_00e56d08 + 0x1cu) = 0xffffffffu;
    recording_word(recording_reset_words_00e56d08 + 12u) = 0;
    recording_word(recording_reset_words_00e56d08 + 16u) = 0;
    recording_word(recording_reset_words_00e56d08 + 20u) = 0;
    recording_word(recording_reset_words_00e56d08) = 0;
    recording_word(recording_reset_words_00e56d08 + 4u) = 0;
    reinterpret_cast<RecordedGridView*>(recording_grid_00e56d28)->clear_00543410();
    reset_recorded_results_00593fc0(recording_results_00e6f86c);
}
}
