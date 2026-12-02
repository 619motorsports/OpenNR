#include "track_path_startup_state.h"
#include "track_frame.h"
#include "core/crt_formatted_output.h"
#include "core/recorded_model_activation.h"
#include "core/task_scheduler.h"
#include "network/recording_events.h"
#include "network/session_protected_double.h"
#include "runtime/rts.h"
#include "runtime/rts_startup.h"
#include "track_path_geometry.h"
#include <cmath>
#include <cstring>
#include <intrin.h>
#include <utility>

#pragma intrinsic(__stosd, _ReadWriteBarrier)

// Keep the foreground callback's direct calls to the named RTS code thunks.
// dllimport or __imp_ aliases would instead call indirectly through the IAT.
extern "C" const char *__cdecl reflap_rts_file_get_home_dir();
extern "C" success __cdecl reflap_rts_file_change_dir(const char *);
extern "C" bool __cdecl reflap_rts_file_exists(const char *);
extern "C" success __cdecl reflap_rts_file_delete(const char *);
extern "C" success __cdecl reflap_rts_file_create(PapyFile **, const char *);
extern "C" success __cdecl reflap_rts_file_write_int32(PapyFile *, long);
extern "C" success __cdecl reflap_rts_file_write(PapyFile *, const void *, unsigned long);
extern "C" success __cdecl reflap_rts_file_close(PapyFile *);
#pragma comment(linker, "/alternatename:_reflap_rts_file_get_home_dir=?fileGetHomeDir@@YAPBDXZ")
#pragma comment(linker, "/alternatename:_reflap_rts_file_change_dir=?fileChDir@@YA?AW4success@@PBD@Z")
#pragma comment(linker, "/alternatename:_reflap_rts_file_exists=?fileExists@@YA_NPBD@Z")
#pragma comment(linker, "/alternatename:_reflap_rts_file_delete=?fileDelete@@YA?AW4success@@PBD@Z")
#pragma comment(linker, "/alternatename:_reflap_rts_file_create=?fileCreate@@YA?AW4success@@PAPAVPapyFile@@PBD@Z")
#pragma comment(linker, "/alternatename:_reflap_rts_file_write_int32=?fileWriteInt32@@YA?AW4success@@PAVPapyFile@@J@Z")
#pragma comment(linker, "/alternatename:_reflap_rts_file_write=?fileWrite@@YA?AW4success@@PAVPapyFile@@PBXK@Z")
#pragma comment(linker, "/alternatename:_reflap_rts_file_close=?fileClose@@YA?AW4success@@PAVPapyFile@@@Z")

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
extern float track_surface_scale_0074b3d4;
extern std::uint8_t track_path_smooth_time_0074848c[];
extern std::uint8_t track_path_selected_00748490[];
extern std::uint8_t track_path_none_007485a4[];
extern std::uint8_t track_path_status_format_007485ac[];
std::int32_t __cdecl format_006c4a91(char*, const char*, ...);
extern std::uint8_t *volatile track_notify_rows_007483e0;
struct TrackRangeFrame;
void __cdecl calculate_track_range_frame_005f5470(
    TrackRangeFrame *, std::uint32_t, std::uint32_t, std::uint32_t);
std::uint32_t __cdecl sampled_input_is_one_0057aa50(std::int32_t);
void __cdecl request_foreground_action_005f74b0(RtsForegroundAction, void *, void *);
void __cdecl stop_recording_00501640();
void __cdecl release_after_refresh_pending_0050d220();
void __cdecl release_track_slot_0050d290(std::uint32_t);
#else
namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];
std::uint32_t __cdecl sampled_input_is_one_0057af40(std::int32_t);
void __cdecl release_track_pending_0050d710();
void __cdecl release_track_slot_0050d780(std::uint32_t);
}
namespace nr::physics {
#endif

namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;

#if defined(NR2003_SERVER_FOREGROUND)
constexpr auto* state = server_zero_state_00760000;
constexpr Word base = 0x00760000, shift = 0xf90;
constexpr auto& surface_scale = track_surface_scale_0074b3d4;
constexpr auto* smoothing = track_path_smooth_time_0074848c;
constexpr auto* selection = track_path_selected_00748490;
constexpr auto* names = track_path_names_00748458;
constexpr auto* none = track_path_none_007485a4;
constexpr auto* pattern = track_path_status_format_007485ac;
constexpr auto format = format_006c4a91;
constexpr auto allocate = ::_memAlloc;
constexpr auto free = ::_memFree;
#else
constexpr auto* state = nr2003::core::main_zero_state_00761000;
constexpr Word base = 0x00761000, shift = 0;
constexpr auto& surface_scale = track_surface_scale_0074c36c;
constexpr auto* smoothing = track_path_smooth_time_00749424;
constexpr auto* selection = track_path_selected_00749428;
constexpr auto* names = track_path_names_007493f0;
constexpr auto* none = track_path_none_0074953c;
constexpr auto* pattern = track_path_status_format_00749544;
constexpr auto format = nr2003::core::format_006c4f81;
constexpr auto allocate = nr2003::menus::mem_allocate_005cfce4;
constexpr auto free = nr2003::core::memory_free_005cfccc;
#endif

constexpr Byte* cell(Word main_address) { return state + (main_address - shift - base); }
template<class T> volatile T& field(Word main_address) {
    return *reinterpret_cast<volatile T*>(cell(main_address));
}
void clear_words(void* buffer, Word count) {
    _ReadWriteBarrier();
    __stosd(static_cast<unsigned long*>(buffer), 0, count);
    _ReadWriteBarrier();
}
} // namespace

// Main 0050D1D0 / Server 0050CCE0.
#if defined(NR2003_SERVER_FOREGROUND)
void __cdecl reset_track_path_status_0050cce0() {
#else
void __cdecl reset_track_path_status_0050d1d0() {
#endif
    field<Word>(0xb8fa94) = 0;
    field<Word>(0xb8fa98) = 0;
    field<Word>(0xb8fa9c) = 0;
    for (unsigned row = 0; row < 3; ++row) field<Byte>(0xb8f830 + row * 80) = 0;
}

// Main 0050DDB0 / Server 0050D8C0.
#if defined(NR2003_SERVER_FOREGROUND)
void __cdecl format_track_path_status_0050d8c0() {
#else
void __cdecl format_track_path_status_0050ddb0() {
#endif
    const Word count = field<Word>(0xb8faa0);
    const Word buffer = field<Word>(0xb8faf0);
    const auto& sample = *reinterpret_cast<const volatile float*>(buffer + count * 28u);
    auto* const text = reinterpret_cast<char*>(cell(0xb8f268));
    auto* const output = reinterpret_cast<char*>(cell(0xb8f8d0));
    format_track_path_values(format, text, reinterpret_cast<const char*>(pattern),
                             reinterpret_cast<const char*>(none),
                             reinterpret_cast<const char* const volatile*>(names),
                             *reinterpret_cast<const volatile std::int32_t*>(selection),
                             sample, *reinterpret_cast<const volatile float*>(smoothing));
    auto* destination = output;
    const char* source = text;
    while ((*destination++ = *source++) != '\0') {}
    field<char*>(0xb8fa9c) = output;
}

#pragma runtime_checks("", off)
// Main 0050D200 / Server 0050CD10.
#if defined(NR2003_SERVER_FOREGROUND)
void __cdecl initialize_track_path_scratch_0050cd10() {
#else
void __cdecl initialize_track_path_scratch_0050d200() {
#endif
    field<Byte>(0xb8fac4) = 0;
    field<Byte>(0xb8fac5) = 0;
    field<Word>(0xb8fad8) = 0;
    field<Word>(0xb8fad4) = 0;
    field<Word>(0xb8fae0) = 0;
    field<Word>(0xb8fadc) = 0;
    field<Byte>(0xb8fad2) = 0;
    field<Byte>(0xb8fad1) = 0;
    field<Byte>(0xb8fad0) = 0;
    field<Word>(0xb8faf8) = 0;
    field<Word>(0xb8faf4) = 0;
    *reinterpret_cast<volatile float*>(smoothing) = 3.0f;
    *reinterpret_cast<volatile std::int32_t*>(selection) = -1;
#if defined(NR2003_SERVER_FOREGROUND)
    reset_track_path_status_0050cce0();
#else
    reset_track_path_status_0050d1d0();
#endif

    const Word row_dwords = ((field<Word>(0xb8faa0) * 3u + 9u) * 8u) / 4u;
    clear_words(field<void*>(0xb8fae4), row_dwords);
    clear_words(field<void*>(0xb8fae8), row_dwords);
    clear_words(field<void*>(0xb8faec), row_dwords);

    auto& scratch = field<void*>(0xb8faf0);
    if (auto* previous = scratch) {
        free(previous);
        scratch = nullptr;
    }
    const Word bytes = field<Word>(0xb8faa0) * 28u + 64u;
    if (allocate(const_cast<void**>(&scratch), bytes)) {
        clear_words(scratch, bytes / 4u);
        *static_cast<volatile Word*>(scratch) = 100;
    }
    field<std::uint16_t>(0xb8f219) = 0;
    clear_words(cell(0xb8f3f0), 0x104);
    field<Word>(0xb8f20c) = 0;
    field<Word>(0xb8f210) = 0;
    field<Word>(0xb8f214) = 0;
    field<Byte>(0xb8f218) = 0;
    clear_words(cell(0xb8f930), 0x4a);
#if defined(NR2003_SERVER_FOREGROUND)
    format_track_path_status_0050d8c0();
#else
    format_track_path_status_0050ddb0();
#endif
    field<Word>(0xb8fac8) = reinterpret_cast<const volatile Word&>(surface_scale);
}

#if !defined(NR2003_SERVER_FOREGROUND)
// Main 0050D370. Reload the saved scale after the release callback.
void __cdecl release_track_path_scratch_0050d370() {
    auto& scratch = field<void*>(0xb8faf0);
    auto* const previous = scratch;
    if (previous) free(previous);
    const Word scale = field<Word>(0xb8fac8);
    if (previous) scratch = nullptr;
    reinterpret_cast<volatile Word&>(surface_scale) = scale;
}
#endif
#pragma runtime_checks("", restore)

#include "track_path_after_refresh.inc"

// Main 0050E280 / Server 0050DD90.
#if defined(NR2003_SERVER_FOREGROUND)
void __cdecl phase_four_provider_0050dd90() {
    after_refresh_body();
}
#endif
}

#if !defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::core {
using nr::physics::after_refresh_body;
void __cdecl phase_four_provider_0050e280() {
    after_refresh_body();
}
}
#endif
