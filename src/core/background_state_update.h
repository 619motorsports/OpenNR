#pragma once
#include <cstdint>

namespace nr2003::core {
// Native views only. Their complete storage extents remain unproved.
extern volatile std::uint8_t background_archive_first_guard_00fa28cc;
extern volatile std::uint8_t background_archive_second_guard_00fa28cb;
extern std::uint8_t background_persistent_flags_00accfcb[];
struct BackgroundStateUpdateView {
    void __thiscall update_archive_0059b830();
    void __thiscall update_phase_0059ba20();
    void __thiscall clear_0059bae0();
    void __thiscall write_objects_0059bc50(void*);
};
struct BackgroundArchiveTreeView {
    void* __thiscall initialize_first_0059d380();
    void* __thiscall initialize_second_0059d430();
    void __thiscall clear_first_0059ceb0();
    void __thiscall clear_second_0059d3a0();
};
void __cdecl update_game_states_0059b650();
void* __cdecl create_background_track_005bf320();
void* __cdecl create_background_session_005bf440();
// Main 005BEF60 constructs the SVCarDescriptor snapshot object.
void* __cdecl create_background_car_005bef60();
struct BackgroundCarSnapshotView { void __thiscall copy_car_005bf0c0(std::uint32_t); };
struct BackgroundTrackCompareView { bool __thiscall matches_0056e810(const void*); };
}
