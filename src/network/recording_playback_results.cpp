#include "recording_playback_results.h"
#include "recording_grid_internal.h"
#include "session_protected_double.h"
#include "core/game_background.h"
#include "core/game_server_track_updates.h"
#include "physics/track_initialization.h"
#include <cstring>

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::network {
// NR2003.exe 00567260, five-byte thunk to the existing selector provider.
std::uint32_t __cdecl selected_recorded_session_00567260() {
    return selected_session_mode_index_0055a6a0();
}
// Main 005672A0 tail-calls 0055A6E0, reading the packed configuration's count at 00C06991.
std::int32_t __cdecl recorded_session_count_005672a0() {
    return static_cast<std::int32_t>(recording_word(core::background_configuration_0055a680() + 0x67));
}
// NR2003.exe 005AA800/005AA840, six/seven bytes. Both views belong to the existing recorded-state aggregate.
std::int32_t __cdecl recorded_session_index_005aa800() {
    return recording_word(recording_reset_words_00e56d08 + 8);
}
std::int32_t __cdecl recorded_session_row_005aa810() {
    return recording_word(recording_reset_words_00e56d08 + 0x0c);
}
// Main 005AA820: signed bounds on the packed session count, then one x87 load.
// 005AA810 is a separate dword row accessor, not the configured duration.
__declspec(naked) double __cdecl recorded_session_duration_005aa820() {
    using core::background_configuration_0055a680;
    using nr::physics::track_constant_006ea4b0;
    __asm {
        call background_configuration_0055a680
        mov ecx, dword ptr [recording_reset_words_00e56d08 + 8]
        test ecx, ecx
        jl no_duration
        cmp ecx, dword ptr [eax + 67h]
        jge no_duration
        fld dword ptr [eax + 8*ecx + 6fh]
        ret
    no_duration:
        fld qword ptr [track_constant_006ea4b0]
        ret
    }
}
std::int32_t __cdecl recorded_lap_key_005aa860() {
    return recording_word(recording_reset_words_00e56d08 + 0x14);
}
double __cdecl recorded_result_cutoff_005aa840() {
    return *reinterpret_cast<const volatile double*>(recording_reset_words_00e56d08);
}
// Main 005AA380, 005AA3B0. Return the shared recording records in place.
RecordedGridView* __cdecl recorded_lap_table_005aa380() {
    return reinterpret_cast<RecordedGridView*>(recording_grid_00e56d28);
}
const void* __cdecl recorded_result_packet_005aa3b0() {
    return recording_results_00e6f86c;
}
// NR2003.exe 005AA390, 18 bytes. The destination is the original recording grid.
void __cdecl copy_recorded_grid_005aa390(RecordedGridView* source) {
    reinterpret_cast<RecordedGridView*>(recording_grid_00e56d28)->copy_rows_00543470(source, 0);
}
// NR2003.exe 00503990, 228 bytes. A valid session publishes its header even when the model callback returns null.
void __cdecl update_recorded_results_00503990() {
    using namespace grid_detail;
    const auto phase = core::game_background_phase_0055a5a0();
    const auto selected = phase == 1 ? static_cast<std::uint32_t>(recorded_session_index_005aa800()) : selected_recorded_session_00567260();
    auto* configuration = core::background_configuration_0055a680();
    reset_recorded_results_00593fc0(recording_results_00e6f86c);
    if (selected == 0xffffffffu) return;
    const auto kind = *reinterpret_cast<const volatile std::int16_t*>(add(configuration, selected * 8u + 0x6bu));
    if (kind <= 0 || kind > 7) return;
    auto* first = core::background_first_object_00538b00();
    using Grid = RecordedGridView* (__thiscall*)(void*, std::uint32_t);
    const auto table = word(first);
    const auto callback = reinterpret_cast<Grid>(word(pointer(table + 0x2cu)));
    auto* source = callback(first, selected);
    if (source != nullptr) {
        copy_recorded_grid_005aa390(source);
        std::uint32_t cutoff[2];
        const double rounded = recorded_result_cutoff_005aa840();
        std::memcpy(cutoff, &rounded, sizeof rounded);
        if (kind == 7) rank_recorded_race_00594340(recording_results_00e6f86c, source, cutoff[0], cutoff[1], 0);
        else rank_recorded_best_00594150(recording_results_00e6f86c, source, cutoff[0], cutoff[1], 0, 0);
    }
    recording_word(recording_results_00e6f86c + 0x1eeu) = 0;
    recording_word(recording_results_00e6f86c + 0x1eau) = selected;
    refresh_recorded_result_states_00594fd0(recording_results_00e6f86c);
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
