#include "track_startup.h"
#include "network/recording_events.h"

#include <cstddef>

namespace {
template<class T>
volatile T& field(std::uint8_t* storage, std::ptrdiff_t offset = 0) {
    return *reinterpret_cast<volatile T*>(storage + offset);
}

using Word = std::int32_t;
using Byte = std::uint8_t;
struct ArchiveMember {
    Byte* cabinet;
    Word index;
};

// Server 005D1E80 / Main 005D2370 map a handle across the cabinet sizes.
ArchiveMember find_archive_member(Byte* catalogue, Word handle) {
    const auto count = field<Word>(catalogue, 0x1314);
    auto* cabinet = catalogue + 4;
    std::uint32_t first = 0;
    for (Word index = 0; index < count; ++index, cabinet += 0x262) {
        const auto end = first + static_cast<std::uint32_t>(field<Word>(cabinet, 0xae));
        if (handle < static_cast<Word>(end))
            return {cabinet, static_cast<Word>(static_cast<std::uint32_t>(handle) - first)};
        first = end;
    }
    return {nullptr, 0};
}

template<class Call>
Call archive_method(Byte* object, unsigned offset) {
    return reinterpret_cast<Call>(field<void*>(field<Byte*>(object), offset));
}

// Server 005D2830 / Main 005D2D20 release the members before notifying the cabinet owner.
void release_archive_member(ArchiveMember member) {
    auto* const cabinet = member.cabinet;
    if (member.index >= field<Word>(cabinet, 0xae)) return;
    auto* const row = cabinet + member.index * 4;
    constexpr unsigned slots[]{0x162, 0x1a2, 0x1e2, 0x222};
    using Close = void (__stdcall*)(Byte*);
    for (auto offset : slots)
        if (auto* const object = field<Byte*>(row, offset)) archive_method<Close>(object, 8)(object);
    field<Byte*>(row, 0x162) = nullptr;
    field<Byte*>(row, 0x1e2) = nullptr;
    field<Byte*>(row, 0x222) = nullptr;
    field<Byte*>(row, 0x1a2) = nullptr;

    auto* const owner = field<Byte*>(cabinet, 4);
    using Prepare = Word (__stdcall*)(Byte*);
    auto ready = archive_method<Prepare>(owner, 0x20)(owner);
    for (unsigned attempt = 1; attempt < 5 && ready != 1; ++attempt)
        ready = archive_method<Prepare>(owner, 0x20)(owner);
    if (ready < 0) return;
    const Word notification[]{0x14, 0x10, 0, 0, 1};
    using Notify = void (__stdcall*)(Byte*, Word, const Word*);
    archive_method<Notify>(owner, 0x18)(owner, 9, notification);
    archive_method<Close>(owner, 0x1c)(owner);
}

template<std::uint32_t origin>
void release_track_archive(Byte* state, Word handle) {
    auto at = [state](std::uint32_t address) { return state + (address - origin); };
    auto* const enabled = at(0x00f5d8b4);
    if (!field<Byte>(at(0x00f5c560)) || !field<Byte>(enabled)) return;
    auto* const catalogue = at(0x00f5c578);
    const auto current = find_archive_member(catalogue, handle);
    if (!current.cabinet || current.index >= field<Word>(current.cabinet, 0xae) ||
        !field<Byte>(current.cabinet, 0x112 + current.index)) return;
    if (field<Byte>(enabled)) {
        const auto live = find_archive_member(catalogue, handle);
        if (live.cabinet && live.index < field<Word>(live.cabinet, 0xae) &&
            field<Byte>(live.cabinet, 0x112 + live.index))
            release_archive_member(live);
    }
    field<Byte>(at(0x00f5c484)) = 0;
}
} // namespace

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
void __cdecl free_track_surface_samples_00510590();
void __cdecl free_track_segments_00510610();
void __cdecl stop_recording_00501640();
void __cdecl request_foreground_action_005f74b0(RtsForegroundAction, void*, void*);

// Server 005D0380 checks the current archive member before unloading it.
void __cdecl unload_track_archive_005d0380(Word handle) {
    release_track_archive<0x00760000>(server_zero_state_00760000, handle);
}

// Server 0054FB70 reads the archive handle on the foreground thread.
void __cdecl unload_chassis_archive_0054fb70(void*, void*) {
    unload_track_archive_005d0380(field<Word>(server_zero_state_00760000, 0x00bf5f2c - 0x00760000));
}

// Server 00550190 stops recording before handing the archive to the foreground.
void __cdecl release_track_chassis_00550190() {
    auto& active = field<Byte>(server_zero_state_00760000, 0x00bf5f2b - 0x00760000);
    if (!active) return;
    stop_recording_00501640();
    request_foreground_action_005f74b0(unload_chassis_archive_0054fb70, nullptr, nullptr);
    active = 0;
}

// Server 0050F2D0 clears the refresh byte after releasing both groups.
void __cdecl release_track_0050f2d0() {
    free_track_surface_samples_00510590();
    free_track_segments_00510610();
    static_cast<volatile std::uint8_t&>(server_zero_state_00760000[0x00bce7a0 - 0x00760000]) = 0;
}
}
#else
namespace nr2003::core {
extern Byte main_zero_state_00761000[0x84f000];
void __cdecl request_foreground_action_005f79a0(RtsForegroundAction, void*, void*);

// Main 005D0870 uses the same catalogue layout at addresses +0xF90.
void __cdecl unload_track_archive_005d0870(Word handle) {
    release_track_archive<0x00761000 - 0xf90>(main_zero_state_00761000, handle);
}

// Main 00550060 reads the live handle at execution time.
void __cdecl unload_chassis_archive_00550060(void*, void*) {
    unload_track_archive_005d0870(field<Word>(main_zero_state_00761000, 0x00bf6ebc - 0x00761000));
}

// Main 00550680 shares the native shutdown order with Server.
void __cdecl stop_session_recording_tools_00550680() {
    auto& active = field<Byte>(main_zero_state_00761000, 0x00bf6ebb - 0x00761000);
    if (!active) return;
    network::stop_recording_00501b30();
    request_foreground_action_005f79a0(unload_chassis_archive_00550060, nullptr, nullptr);
    active = 0;
}
}

namespace nr::physics {

// Main 0050F7C0, 18 bytes. Publish the refresh byte after both release calls.
void __cdecl release_track_0050f7c0() {
    free_track_surface_samples_00510a80();
    free_track_segments_00510b00();
    static_cast<volatile std::uint8_t&>(track_refresh_flag_00bcf730)=0;
}

}
#endif
