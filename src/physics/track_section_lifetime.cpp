#include "track_sections.h"
#include "core/game_background.h"
#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
}
#else
#include "core/background_state_release.h"
namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];
}
#endif

namespace {
using nr2003::core::background_detail::foreground_method;
using nr2003::core::background_detail::release_foreground_object;

// Both images use the same offsets within their existing loader-zero backing.
#if defined(NR2003_SERVER_FOREGROUND)
constexpr auto section_state = nr2003::server::server_zero_state_00760000 + (0x00d94500 - 0x00760000);
#else
constexpr auto section_state = nr2003::core::main_zero_state_00761000 + (0x00d95490 - 0x00761000);
#endif

constexpr unsigned start_finish_view = 0x1b8;
constexpr unsigned stop_go_view = 0x40;
constexpr unsigned pit_view = 0x14;

template<class T>
volatile T& section_field(unsigned offset) {
    // The indexed entries use a wrapping Win32 scaled index.
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(section_state) + offset);
}

void* volatile& section_slot(unsigned offset) {
    return section_field<void*>(offset);
}

void clear_field(unsigned offset) {
    section_field<std::uint32_t>(offset) = 0;
}

void detach_view(std::uint32_t owner, unsigned offset) {
    if (owner) {
        if (auto* const view = section_slot(offset)) {
            auto* const scene = reinterpret_cast<void*>(owner);
            foreground_method<void (__thiscall*)(void*, void*)>(scene, 0x44)(scene, view);
        }
    }
}

void clear_view(unsigned view_offset, unsigned buffer_offset) {
    release_foreground_object(section_slot(view_offset));
    if (auto* const buffer = section_slot(buffer_offset)) {
#if defined(NR2003_SERVER_FOREGROUND)
        ::_memFree(buffer); // Server 005CF7DC
#else
        nr2003::core::memory_free_005cfccc(buffer);
#endif
        section_slot(buffer_offset) = nullptr;
    }
}

template<std::size_t Count>
void release_owners(void* current, const unsigned (&offsets)[Count]) {
    for (std::size_t i = 0; i != Count; ++i) {
        release_foreground_object(current);
        // The callback may replace the next owner. Sample it before clearing the prior one.
        if (i + 1 != Count) current = section_slot(offsets[i + 1]);
        section_slot(offsets[i]) = nullptr;
    }
}

void clear_start_finish() {
    clear_view(start_finish_view, 0x1f0);
    auto* const first = section_slot(0x1d0);
    for (unsigned offset = start_finish_view; offset != 0x1d0; offset += 4) clear_field(offset);
    static constexpr unsigned owners[]{0x1d0, 0x1d8, 0x1dc, 0x1e8, 0x1ec, 0x1e0, 0x1e4};
    release_owners(first, owners);
    clear_field(0x1d4);
}

void clear_stop_go(unsigned index_offset) {
    clear_view(stop_go_view + index_offset, 0x98 + index_offset);
    static constexpr unsigned cleared[]{stop_go_view, 0xa0, 0x20, 0x6c};
    for (unsigned offset : cleared) clear_field(offset + index_offset);
}

void clear_pit(unsigned index_offset) {
    clear_view(pit_view + index_offset, 0x28 + index_offset);
    auto* const first = section_slot(0x7c + index_offset);
    static constexpr unsigned cleared[]{pit_view, 0x58, 0x50, 0x74, 0x38, 0x48};
    for (unsigned offset : cleared) clear_field(offset + index_offset);
    release_foreground_object(first);
    auto* const next = section_slot(0x1f4);
    section_slot(0x7c + index_offset) = nullptr;
    static constexpr unsigned owners[]{0x1f4, 0x1f8};
    release_owners(next, owners);
    clear_field(0x84 + index_offset);
}

unsigned indexed_offset(std::int32_t index) {
    return static_cast<unsigned>(index) * 4u;
}

template<auto ReleaseStartFinish, auto ReleaseStopGo, auto ReleasePit>
__forceinline void release_track_sections(std::uint32_t owner) {
    ReleaseStartFinish(owner);
    for (std::int32_t index = 0; index != 2; ++index) ReleaseStopGo(owner, index);
    for (std::int32_t index = 0; index != 2; ++index) ReleasePit(owner, index);
}
}

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
__declspec(noinline) void __cdecl clear_start_finish_flagger_005980d0() {
    clear_start_finish();
}

__declspec(noinline) void __cdecl clear_stop_go_flagger_005981f0(std::int32_t index) {
    clear_stop_go(indexed_offset(index));
}

__declspec(noinline) void __cdecl clear_pit_flagger_00598280(std::int32_t index) {
    clear_pit(indexed_offset(index));
}

__declspec(noinline) void __cdecl release_start_finish_flagger_005980b0(std::uint32_t owner) {
    detach_view(owner, start_finish_view);
    clear_start_finish_flagger_005980d0();
}

__declspec(noinline) void __cdecl release_stop_go_flagger_005981c0(std::uint32_t owner, std::int32_t index) {
    detach_view(owner, stop_go_view + indexed_offset(index));
    clear_stop_go_flagger_005981f0(index);
}

__declspec(noinline) void __cdecl release_pit_flagger_00598250(std::uint32_t owner, std::int32_t index) {
    detach_view(owner, pit_view + indexed_offset(index));
    clear_pit_flagger_00598280(index);
}

__declspec(noinline) void __cdecl release_track_sections_00598070(std::int32_t owner) {
    release_track_sections<release_start_finish_flagger_005980b0,
                           release_stop_go_flagger_005981c0,
                           release_pit_flagger_00598250>(static_cast<std::uint32_t>(owner));
}
}
#else
namespace nr::physics {
__declspec(noinline) void __cdecl clear_start_finish_flagger_005985c0() {
    clear_start_finish();
}

__declspec(noinline) void __cdecl clear_stop_go_flagger_005986e0(std::int32_t index) {
    clear_stop_go(indexed_offset(index));
}

__declspec(noinline) void __cdecl clear_pit_flagger_00598770(std::int32_t index) {
    clear_pit(indexed_offset(index));
}

__declspec(noinline) void __cdecl release_start_finish_flagger_005985a0(std::uint32_t owner) {
    detach_view(owner, start_finish_view);
    clear_start_finish_flagger_005985c0();
}

__declspec(noinline) void __cdecl release_stop_go_flagger_005986b0(std::uint32_t owner, std::int32_t index) {
    detach_view(owner, stop_go_view + indexed_offset(index));
    clear_stop_go_flagger_005986e0(index);
}

__declspec(noinline) void __cdecl release_pit_flagger_00598740(std::uint32_t owner, std::int32_t index) {
    detach_view(owner, pit_view + indexed_offset(index));
    clear_pit_flagger_00598770(index);
}

__declspec(noinline) void __cdecl release_track_sections_00598560(std::int32_t owner) {
    release_track_sections<release_start_finish_flagger_005985a0,
                           release_stop_go_flagger_005986b0,
                           release_pit_flagger_00598740>(static_cast<std::uint32_t>(owner));
}

// 00599100..005991D6: start/finish first, then the two stop/go and two pit slots.
void __cdecl attach_track_sections_00599100(void* scene) {
    detail::attach_track_section_rows(scene, track_section_view_00d95680,
                                      track_section_view_00d95528, track_section_view_00d954b8);
}
}
#endif
