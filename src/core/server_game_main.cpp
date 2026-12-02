#include "../graphics/main_model_draw_dependencies.h"
#include "../graphics/main_model_render_selection.h"
#include "../menus/audio_tick.h"
#include "../network/rts_ring.h"
#include "../runtime/rts.h"
#include "background_queue_dispatch.h"
#include "background_state_acquire.h"
#include "background_state_release.h"
#include "background_state_tree_lifecycle.h"
#include "crt_strings.h"
#include "filter_startup.h"
#include "game_background.h"
#include "game_main.h"
#include "menus/resource_manager.h"
#include "session_voice_lifecycle.h"
#include "session_voice_load.h"
#include <mmsystem.h>
#include "game_voice_transport.h"
#include "platform_input.h"
#include "platform_input_calibration_math.h"
#include "race_crash_providers.h"
#include "random.h"
#include "series_profiles.h"
#include "session_bank_release.h"
#include "session_model_geometry.h"
#include "session_model_type_tree.h"
#include "task_scheduler.h"

#include <cstddef>
#include <cstring>
#include <intrin.h>
#include <mmsystem.h>
#include <new>
#include <tapi.h>

extern "C" __declspec(dllimport) HRESULT WINAPI DirectInputCreateA(HINSTANCE,
                                                                   DWORD,
                                                                   void **,
                                                                   void *);
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:__imp__DirectInputCreateA@16=__imp__DirectInputCreateA")

namespace nr2003::server {

char **game_arguments_00893d54;
std::int32_t game_argument_count_00893d58;
char renderer_initial_byte_00893d9c;
std::uint8_t task_flag_00f7196c;
std::uint8_t dedicated_mode_veto_00c5e489;
std::uint8_t dedicated_mode_override_00c5e495;
std::uint8_t dedicated_mode_default_00c5c3ee;

std::int32_t requested_value_00b8e1d0;
std::int32_t active_value_00b8e1d4;
std::uint8_t sequences_enabled_0072c590 = 1;
std::uint8_t menu_animations_enabled_0072c591 = 1;
extern std::uint8_t modem_disabled_00c07218;
char renderer_filename_0072b6f8[256] = "rend_ogl.dll";

HMODULE renderer_module_00f5d8bc;
HWND renderer_window_00f5d8c0;
void *renderer_context_00f5d8c4;
void *renderer_auxiliary_00f5d8c8;
void *renderer_surface_00f5d8cc;
void *renderer_00f5d8e4;

// 005C2450 and 005C2870 step through 44 packed records.
alignas(8) std::uint8_t socket_contexts_00f0c708[44][0x128d];
volatile std::int32_t channel_limit_007520a0 = 4;
extern volatile std::uint32_t loopback_defaults_00752ef4[4];

// 005C2860 tests the state word, not the first byte.
void *__cdecl primary_context_005c2860() {
  auto *const context = socket_contexts_00f0c708[0];
  std::uint32_t state;
  std::memcpy(&state, context + 1, sizeof state);
  return state ? context : nullptr;
}

// 005C2830.
std::int32_t __cdecl context_mode_005c2830(void *context) {
  const std::int32_t *mode;
  std::memcpy(&mode, static_cast<const std::uint8_t *>(context) + 9,
              sizeof mode);
  return mode ? *mode : 0;
}

// Server 005C2800 accepts only starts of entries in the context array.
bool __cdecl is_socket_context_005c2800(const void *context) {
  const auto first =
      reinterpret_cast<std::uintptr_t>(socket_contexts_00f0c708[0]);
  const auto last =
      reinterpret_cast<std::uintptr_t>(socket_contexts_00f0c708[43]);
  const auto value = reinterpret_cast<std::uintptr_t>(context);
  return value >= first && value <= last &&
         (value - first) % sizeof(*socket_contexts_00f0c708) == 0;
}

// 005C2850 reads the packed status word at +1.
std::int32_t __cdecl context_state_005c2850(const void *context) {
  std::int32_t state;
  std::memcpy(&state, static_cast<const std::uint8_t *>(context) + 1,
              sizeof state);
  return state;
}

HINSTANCE __cdecl application_instance_005f4bd0();
void __cdecl dispatch_tapi_call_005c9160(std::uint32_t, std::uint32_t, void *,
                                         std::uint32_t, std::uint32_t,
                                         std::uint32_t);
void __cdecl set_tapi_state_005c9d00(void *, std::uint32_t);
void __cdecl set_socket_error_005c2c80(void *, std::uint32_t);

std::uint8_t tapi_disabled_00f5661c;
std::uint8_t tapi_initialized_00f56609;
HLINEAPP tapi_application_00f5660c;
DWORD tapi_device_count_00f56610;

namespace {

volatile std::uintptr_t tapi_module_00f9ca74;
volatile std::uintptr_t tapi_initialize_00f9cc0c;
volatile std::uintptr_t tapi_shutdown_00f9cd14;
constexpr auto tapi_unavailable = ~std::uintptr_t{0};

} // namespace

// 006BEDF8, 006C0AE2 and 006C1E35 keep separate module and export status.
std::uintptr_t __cdecl tapi_export(const char *name,
                                   volatile std::uintptr_t &slot) {
  const auto cached = slot;
  if (cached != 0)
    return cached;
  auto module = tapi_module_00f9ca74;
  if (!module) {
    module = reinterpret_cast<std::uintptr_t>(LoadLibraryA("TAPI32.DLL"));
    tapi_module_00f9ca74 = module;
    if (!module)
      tapi_module_00f9ca74 = module = tapi_unavailable;
  }
  if (module != tapi_unavailable) {
    const auto address = reinterpret_cast<std::uintptr_t>(
        GetProcAddress(reinterpret_cast<HMODULE>(module), name));
    slot = address;
    if (address != 0)
      return address;
  }
  slot = tapi_unavailable;
  return tapi_unavailable;
}

// 005C2B70: when no socket matches, use the first live alternate.
std::uint8_t *__cdecl find_socket_context(void *socket) {
  auto matches = [socket](const std::uint8_t *row) {
    const void *owner;
    std::memcpy(&owner, row + 9, sizeof owner);
    return owner == socket;
  };
  auto &rows = socket_contexts_00f0c708;
  if (rows[0][0] && matches(rows[0]))
    return rows[0];
  for (std::size_t i = 1; i != 44; ++i) {
    if (rows[i][0] && matches(rows[i]))
      return rows[i];
  }
  for (std::size_t i = 1; i != 44; ++i) {
    if (rows[i][0])
      return rows[i];
  }
  return nullptr;
}

namespace {

// 005C90F0. A close reports the context error before updating modem state.
void CALLBACK tapi_callback_005c90f0(DWORD device, DWORD message,
                                     DWORD_PTR instance, DWORD_PTR first,
                                     DWORD_PTR second, DWORD_PTR third) {
  auto *const socket = reinterpret_cast<void *>(instance);
  if (message == LINE_CALLSTATE) {
    dispatch_tapi_call_005c9160(device, LINE_CALLSTATE, socket, first, second,
                                third);
  } else if (message == LINE_CLOSE) {
    auto read_modem = [socket] {
      std::uint8_t *modem;
      std::memcpy(&modem, static_cast<const std::uint8_t *>(socket) + 8,
                  sizeof modem);
      return modem;
    };
    std::uint32_t state;
    std::memcpy(&state, read_modem(), sizeof state);
    if (state == 0)
      return;
    set_socket_error_005c2c80(socket, 0x41c);
    set_tapi_state_005c9d00(socket, 4);
    read_modem()[12] = 1;
  }
}

} // namespace

// 005C8240 and 005C8280.
void __cdecl begin_005c8240(const char *name) {
  if (tapi_disabled_00f5661c)
    return;
  const auto instance = application_instance_005f4bd0();
  const auto initialize =
      tapi_export("lineInitialize", tapi_initialize_00f9cc0c);
  tapi_initialized_00f56609 =
      initialize != tapi_unavailable &&
      reinterpret_cast<decltype(&::lineInitialize)>(initialize)(
          &tapi_application_00f5660c, instance, tapi_callback_005c90f0, name,
          &tapi_device_count_00f56610) == 0;
}

void __cdecl end_005c8280() {
  if (tapi_disabled_00f5661c || tapi_initialized_00f56609 != 1)
    return;
  if (const auto application = tapi_application_00f5660c) {
    const auto shutdown = tapi_export("lineShutdown", tapi_shutdown_00f9cd14);
    if (shutdown != tapi_unavailable)
      reinterpret_cast<decltype(&::lineShutdown)>(shutdown)(application);
    tapi_application_00f5660c = 0;
  }
  tapi_initialized_00f56609 = 0;
}

std::int32_t __cdecl value_00500300() { return active_value_00b8e1d4; }
std::int32_t __cdecl requested_value_005002f0() {
  return requested_value_00b8e1d0;
}
void __cdecl set_value_005002e0(std::int32_t value) {
  requested_value_00b8e1d0 = value;
}
std::int32_t __cdecl desktop_depth_005d2ea0();
std::uint8_t __cdecl value_00443070() { return sequences_enabled_0072c590; }
void __cdecl set_sequences_enabled_00443080(std::uint8_t enabled) {
  sequences_enabled_0072c590 = enabled;
}
std::uint8_t __cdecl value_00443090() {
  return menu_animations_enabled_0072c591;
}
void __cdecl set_menu_animations_enabled_004430a0(std::uint8_t enabled) {
  menu_animations_enabled_0072c591 = enabled;
  task_flag_00f7196c = enabled == 0;
}
void __cdecl begin_window_004e7f60(const char *confidentiality,
                                   const char *version, const char *product,
                                   const char *intro, std::uint8_t option,
                                   std::int32_t x, std::int32_t y,
                                   std::int32_t width, std::int32_t height);
std::uint32_t __cdecl value_0055d050() { return modem_disabled_00c07218 == 0; }
void __cdecl set_modem_enabled_0055d090(std::uint8_t enabled) {
  modem_disabled_00c07218 = enabled == 0;
}
void __cdecl begin_0061c850(const char *, const char *);
void __cdecl begin_00415220();
void __cdecl end_004152e0();
void __cdecl begin_00581220();
void *__cdecl crt_allocate_006c634a(std::uint32_t);
void __cdecl crt_free_006c6261(void *);

using FilterAllocate = void *(__cdecl *)(std::uint32_t);
using FilterFree = void(__cdecl *)(void *);
FilterAllocate volatile filter_allocate_00746b74 = crt_allocate_006c634a;
FilterFree volatile filter_free_00746b78 = crt_free_006c6261;
const char *volatile filter_names_00734828[2] = {"filter.rx",
                                                 "filter_relaxed.rx"};
const char *volatile filter_exclusion_names_00734858[2] = {
    "ex_filter.rx", "ex_filter_relaxed.rx"};
void *volatile filters_008b731c[2];
void *volatile exclusion_filters_008b7350[2];

namespace {

// 004697B0 and 00469890 use their incoming stack words as RTS output cells.
#pragma optimize("", off)
__declspec(noinline) void *__cdecl allocate_filter_004697b0(std::uint32_t) {
  auto *home = static_cast<void **>(_AddressOfReturnAddress()) + 1;
  const auto size = reinterpret_cast<std::uintptr_t>(*home);
  const auto status = ::_memAlloc(home, size);
  auto *const buffer = *static_cast<void *volatile *>(home);
  return status ? buffer : nullptr;
}

__declspec(noinline) int __cdecl load_filter_00469890(void **, const char *) {
  auto *homes = static_cast<std::uintptr_t *>(_AddressOfReturnAddress()) + 1;
  auto *const output = reinterpret_cast<void *volatile *>(homes[0]);
  if (!output)
    return 0;
  const auto *const name = reinterpret_cast<const char *>(homes[1]);
  if (!name)
    return 0;
  if (::fileChDir(::fileGetHomeDir()) && ::fileChDir("layout")) {
    auto *const file_cell = reinterpret_cast<PapyFile **>(homes);
    if (::libfileOpenRead(file_cell, name)) {
      auto &file = *static_cast<PapyFile *volatile *>(file_cell);
      const auto size = ::fileSize(file);
      if (static_cast<std::int32_t>(size) > 0) {
        auto *const buffer_cell = reinterpret_cast<void **>(homes + 1);
        const auto status = ::_memAlloc(buffer_cell, size);
        auto *const stored = *static_cast<void *volatile *>(buffer_cell);
        auto *const buffer =
            status ? static_cast<std::uint8_t *>(stored) : nullptr;
        *output = buffer;
        if (buffer) {
          if (::_fileReadExact(file, buffer, size) == 1) {
            std::int32_t length;
            std::memcpy(&length, buffer + 4, sizeof length);
            for (std::int32_t i = 8; i < length; ++i)
              buffer[i] ^= 0xba;
            const auto end = reinterpret_cast<std::uintptr_t>(buffer) +
                             static_cast<std::uint32_t>(length);
            core::fix_filter_pointers_004e34f0(buffer,
                                               reinterpret_cast<void *>(end));
            ::fileClose(file);
            return 1;
          }
          ::_memFree(buffer);
        }
      }
      ::fileClose(file);
    }
  }
  *output = nullptr;
  return 0;
}
#pragma optimize("", on)

void __cdecl free_filter_004697d0(void *buffer) {
  if (buffer)
    ::_memFree(buffer);
}

} // namespace

// 004697F0 -> 00469800. Keep a filter only when its exclusion file also loads.
void __cdecl begin_004697f0() {
  filter_allocate_00746b74 = allocate_filter_004697b0;
  filter_free_00746b78 = free_filter_004697d0;
  for (unsigned i = 0; i != 2; ++i) {
    const auto *name = filter_names_00734828[i];
    auto &filter = filters_008b731c[i];
    auto &exclusion = exclusion_filters_008b7350[i];
    filter = nullptr;
    exclusion = nullptr;
    if (load_filter_00469890(const_cast<void **>(&filter), name) &&
        load_filter_00469890(const_cast<void **>(&exclusion),
                             filter_exclusion_names_00734858[i]))
      continue;
    free_filter_004697d0(filter);
    free_filter_004697d0(exclusion);
    filter = nullptr;
    exclusion = nullptr;
  }
}

// 004699B0 -> 004699C0.
void __cdecl end_004699b0() {
  for (unsigned i = 0; i != 2; ++i) {
    auto &filter = filters_008b731c[i];
    auto &exclusion = exclusion_filters_008b7350[i];
    free_filter_004697d0(filter);
    free_filter_004697d0(exclusion);
    filter = nullptr;
    exclusion = nullptr;
  }
}

void __cdecl begin_0060ddc0(std::uint8_t, std::uint32_t, std::uint32_t,
                            std::uint32_t);
void __cdecl end_0060df00();

void __cdecl begin_0041c0e0();
void __cdecl end_0041c100();

std::uint32_t __cdecl mode_0056ddc0();
std::uint8_t __cdecl begin_audio_device_004ee320(std::int32_t);
void __cdecl end_audio_device_004ee430();
std::int32_t __cdecl load_sound_banks_00556560();
void __cdecl release_sound_banks_005566c0();
void *__cdecl create_callback_voice_004ed650(std::uint32_t, std::uint32_t,
                                             void *, std::uint32_t);

volatile std::uint32_t sound_flags_00c00300[40];
volatile std::uint8_t sound_dispatch_enabled_00731a3a = 1;
alignas(4) std::uint8_t sound_dispatch_state_008a1fd0[0x9d8];
void *volatile sound_dispatch_source_00731a3c = sound_dispatch_state_008a1fd0;
void *volatile sound_dispatch_voice_008a29dc;
volatile std::uint8_t sound_dispatch_running_008a2a64;

std::int32_t __cdecl register_exit_006c4a50(void(__cdecl *)());
extern "C" void *(__thiscall *server_stream_construct_006e862c)(void *,
                                                                std::uint32_t,
                                                                bool, bool);
extern "C" void(__thiscall *server_stream_destroy_006e8628)(void *);
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:_server_stream_construct_006e862c=__imp_??0cBufferedMultiStreamingReadFromFile@@QAE@I_N0@Z")
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:_server_stream_destroy_006e8628=__imp_??1cBufferedMultiStreamingReadFromFile@@UAE@XZ")

void __cdecl initialize_streaming_source_00452f80() {
  server_stream_construct_006e862c(sound_dispatch_state_008a1fd0, 0x281c, false,
                                   false);
}

void __cdecl dispose_streaming_source_00452fb0() {
  server_stream_destroy_006e8628(sound_dispatch_state_008a1fd0);
}

std::int32_t __cdecl register_streaming_source_exit_00452fa0() {
  return register_exit_006c4a50(dispose_streaming_source_00452fb0);
}

// Server C++ initializer slot 890 at 0071ADE8.
void __cdecl start_streaming_source_00452f70() {
  initialize_streaming_source_00452f80();
  register_streaming_source_exit_00452fa0();
}

void __cdecl initialize_sound_flags_00556f10() {
  auto &f = sound_flags_00c00300;
  for (unsigned i = 0; i != 20; ++i) {
    f[i] = 0;
    f[20 + i] = 2;
  }
  f[13] = 3;
  f[15] = 1;
  f[16] = 1;
  f[18] = 1;
  f[19] = 1;
  f[11] = 2;
  f[5] = 2;
  f[6] = 2;
  f[7] = 2;
  f[8] = 2;
  f[14] = 2;
  f[12] = 2;
  f[9] = 2;
  f[33] = 3;
  f[29] = 2;
}

void __cdecl initialize_sound_dispatch_004530b0() {
  if (!sound_dispatch_enabled_00731a3a)
    return;
  sound_dispatch_voice_008a29dc = create_callback_voice_004ed650(
      0x3f800000, 0, sound_dispatch_state_008a1fd0, 0);
  sound_dispatch_running_008a2a64 = 1;
}

void __cdecl dispose_sound_dispatch_00453110() {
  if (!sound_dispatch_enabled_00731a3a)
    return;
  auto *voice = sound_dispatch_voice_008a29dc;
  if (!voice)
    return;
  using DeleteVoice = void *(__thiscall *)(void *, std::uint8_t);
  reinterpret_cast<DeleteVoice>((*static_cast<void ***>(voice))[0])(voice, 1);
  auto *source = sound_dispatch_source_00731a3c;
  sound_dispatch_voice_008a29dc = nullptr;
  using Stop = void(__thiscall *)(void *);
  reinterpret_cast<Stop>((*static_cast<void ***>(source))[14])(source);
  sound_dispatch_running_008a2a64 = 0;
}

// Server 00453070 and 00453090 are thunks to these dispatch methods.

std::int32_t __cdecl begin_00556850() {
  if (static_cast<int>(::fileChDir(::fileGetHomeDir())) == 0)
    return 0;
  initialize_sound_flags_00556f10();
  if (static_cast<std::uint8_t>(mode_0056ddc0()) ||
      !begin_audio_device_004ee320(0))
    return 1;
  if (!load_sound_banks_00556560())
    return 0;
  initialize_sound_dispatch_004530b0();
  return 1;
}

// Server 005568A0. Release dispatch before the sound banks and device.
void __cdecl end_005568a0() {
  dispose_sound_dispatch_00453110();
  release_sound_banks_005566c0();
  end_audio_device_004ee430();
}

// Server 00556E80..00556E8F.
void __cdecl update_foreground_audio_00556e80() {
  if (!static_cast<std::uint8_t>(mode_0056ddc0()))
    update_audio_tick_004eef00();
}

void __cdecl poll_platform_input_005cff50();
std::uint32_t __cdecl sample_foreground_pointer_00619690();
void __cdecl pump_foreground_messages_0060f8b0();
void __cdecl transfer_foreground_events_0061a2c0(void *);
extern network::RtsRingDescriptor game_foreground_ring_00c0658c;
std::uint32_t game_foreground_poll_count_00ee0090;

// Server 005BE510..005BE550. DEC uses the sign bit even when it wraps.
void __cdecl game_interrupt_005be510() {
  if (!static_cast<std::uint8_t>(mode_0056ddc0())) {
    poll_platform_input_005cff50();
  } else if ((--game_foreground_poll_count_00ee0090 & 0x80000000u) != 0) {
    game_foreground_poll_count_00ee0090 = 8;
    poll_platform_input_005cff50();
  }
  update_foreground_audio_00556e80();
  sample_foreground_pointer_00619690();
  pump_foreground_messages_0060f8b0();
  transfer_foreground_events_0061a2c0(&game_foreground_ring_00c0658c);
}

HWND __cdecl main_window_005f4bc0();
std::uint32_t __cdecl interrupt_count_005f77e0();
extern "C" int(__cdecl *server_windows_version_006e8534)();
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:_server_windows_version_006e8534=__imp_?versionGetWindowsVersion@@YAHXZ")

namespace {
void **methods(void *receiver) { return *static_cast<void ***>(receiver); }

void release_input_interface(void *receiver) {
  using Release = ULONG(WINAPI *)(void *);
  reinterpret_cast<Release>(methods(receiver)[2])(receiver);
}

int __cdecl windows_version_005cf9c2() {
  return server_windows_version_006e8534();
}
} // namespace

#pragma pack(push, 1)
struct PlatformInputDevice {
  const void *volatile table;
  void *native_interface;
  std::uint8_t before_prepared[0xa0];
  std::uint8_t axes_prepared;
  std::uint8_t buttons_prepared;
  std::uint8_t before_axis_count[4];
  std::uint32_t axis_count;
  std::uint8_t rest[0x1b0];

  std::uint32_t __thiscall initialize_005d2220(void *);
  void __thiscall release_005d24f0();
};

struct PlatformInputContext {
  const void *volatile table;
  PlatformInputDevice devices[8];
  volatile std::uint32_t count;
  volatile std::uint32_t last_poll_tick;
  JOYINFO legacy_joysticks[2];

  PlatformInputContext *__thiscall initialize_005d1e30();
  void __thiscall dispose_005d1e60();
  std::uint32_t __thiscall add_device_005d1f60(void *);
  void __thiscall prepare_005d1fb0();
  void __thiscall release_005d2030();
  void __thiscall query_axes_005d2070(std::uint32_t *, std::uint32_t);
  std::uint32_t __thiscall query_buttons_005d2110(std::uint32_t);
  void __thiscall refresh_005d2180(std::uint32_t);
};
#pragma pack(pop)
static_assert(sizeof(PlatformInputDevice) == 0x262);
static_assert(offsetof(PlatformInputDevice, axis_count) == 0xae);
static_assert(offsetof(PlatformInputContext, count) == 0x1314);
static_assert(offsetof(PlatformInputContext, last_poll_tick) == 0x1318);
static_assert(offsetof(PlatformInputContext, legacy_joysticks) == 0x131c);
static_assert(sizeof(PlatformInputContext) == 0x133c);

static_assert(sizeof(PDevice) == 4);
alignas(PDevice) std::byte input_driver_00f5c570[sizeof(PDevice)]{};
alignas(4) PlatformInputContext input_context_00f5c578{};

namespace {

PDevice *input_driver() {
  return std::launder(reinterpret_cast<PDevice *>(input_driver_00f5c570));
}

PlatformInputContext *__fastcall
delete_input_context_005d2c50(PlatformInputContext *, void *, std::uint8_t);
PlatformInputDevice *__fastcall
delete_input_device_005d2c30(PlatformInputDevice *, void *, std::uint8_t);

using DeleteInputContext = decltype(&delete_input_context_005d2c50);
using DeleteInputDevice = decltype(&delete_input_device_005d2c30);
constexpr DeleteInputContext input_context_table_006f75c8[] = {
    delete_input_context_005d2c50};
constexpr DeleteInputDevice input_device_table_006f75cc[] = {
    delete_input_device_005d2c30};
static_assert(sizeof(input_context_table_006f75c8) == 4);
static_assert(sizeof(input_device_table_006f75cc) == 4);

// EDX is unused: fastcall supplies the native ECX receiver and one stack slot.
PlatformInputContext *__fastcall
delete_input_context_005d2c50(PlatformInputContext *context, void *,
                              std::uint8_t flags) {
  context->dispose_005d1e60();
  if (flags & 1)
    ::_memFree(context); // Server 00401CF0 -> 005CF7DC.
  return context;
}

PlatformInputDevice *__fastcall
delete_input_device_005d2c30(PlatformInputDevice *device, void *,
                             std::uint8_t flags) {
  device->table = input_device_table_006f75cc;
  if (flags & 1)
    ::_memFree(device);
  return device;
}

} // namespace

PlatformInputContext *__thiscall PlatformInputContext::initialize_005d1e30() {
  for (auto &device : devices)
    device.table = input_device_table_006f75cc;
  table = input_context_table_006f75c8;
  count = 0;
  last_poll_tick = 0;
  return this;
}

void __thiscall PlatformInputContext::dispose_005d1e60() {
  table = input_context_table_006f75c8;
  for (unsigned i = 8; i != 0;)
    devices[--i].table = input_device_table_006f75cc;
}

PDevice *__cdecl initialize_input_driver_005d1640() {
  return ::new (input_driver_00f5c570) PDevice;
}

void __cdecl dispose_input_driver_005d1660() { input_driver()->~PDevice(); }

std::int32_t __cdecl register_input_driver_exit_005d1650() {
  return register_exit_006c4a50(dispose_input_driver_005d1660);
}

// Server C++ initializer slot 3424 at 0071D580.
void __cdecl start_input_driver_005d1630() {
  initialize_input_driver_005d1640();
  register_input_driver_exit_005d1650();
}

PlatformInputContext *__cdecl initialize_input_context_005d1680() {
  return input_context_00f5c578.initialize_005d1e30();
}

void __cdecl dispose_input_context_005d16a0() {
  input_context_00f5c578.dispose_005d1e60();
}

std::int32_t __cdecl register_input_context_exit_005d1690() {
  return register_exit_006c4a50(dispose_input_context_005d16a0);
}

// Server C++ initializer slot 3425 at 0071D584.
void __cdecl start_input_context_005d1670() {
  initialize_input_context_005d1680();
  register_input_context_exit_005d1690();
}

volatile std::uint8_t platform_active_00f5c560;
volatile std::uint8_t input_direct_mode_00f5d8b4;
volatile std::uint8_t input_initialized_00f5d8b5;
volatile std::uint8_t input_nt_driver_00f5d8b6;
void *volatile input_direct_interface_00f5d8b8;

volatile std::uint32_t input_count_00f5c278;
volatile std::uint32_t input_mask_00f5c27c;
volatile std::uint32_t input_minimum_00f5c280[16];
volatile std::uint32_t input_low_limit_00f5c2c0[16];
volatile std::uint32_t input_center_00f5c300[16];
volatile std::uint32_t input_maximum_00f5c340[16];
volatile std::uint32_t input_high_limit_00f5c380[16];
volatile std::uint32_t input_curve_mask_00f5c3c0;
volatile std::uint32_t input_quadratic_00f5c3c4[16];
volatile std::uint32_t input_linear_00f5c404[16];
volatile std::uint32_t input_constant_00f5c444[16];
volatile std::uint32_t input_samples_00f5c488[16];
volatile std::uint32_t input_sample_tick_00f5c4c8;
std::uint32_t input_raw_centers_00f5c4d0[16];
volatile std::uint32_t input_previous_buttons_00f5c510;
volatile std::uint32_t input_start_tick_00f5c514;
volatile std::uint32_t input_axis_indices_00f5c518[16];
volatile std::uint32_t input_buttons_00f5c558;
volatile std::uint32_t input_button_changes_00f5c55c;

namespace {
using namespace input_calibration;

float axis_float(std::uint32_t bits) {
  float value;
  std::memcpy(&value, &bits, sizeof value);
  return value;
}

std::uint32_t axis_bits(float value) {
  std::uint32_t bits;
  std::memcpy(&bits, &value, sizeof bits);
  return bits;
}

std::int32_t axis_magnitude(std::uint32_t value) {
  const auto sign = 0u - (value >> 31);
  return static_cast<std::int32_t>((value ^ sign) - sign);
}

} // namespace

void __cdecl input_update_axis_005cffe0(std::int32_t axis) {
  const auto mapping = input_axis_indices_00f5c518[axis];
  const auto maximum = input_maximum_00f5c340[axis];
  auto sample = input_raw_centers_00f5c4d0[mapping];
  std::uint32_t minimum = 0;
  const auto max_signed = static_cast<std::int32_t>(maximum);
  bool narrow_span;
  if (max_signed >= 0)
    minimum = input_minimum_00f5c280[axis];
  if (max_signed >= 0 && static_cast<std::int32_t>(minimum) >= 0) {
    narrow_span = small_axis_span(static_cast<std::int32_t>(maximum - minimum),
                                  input_center_00f5c300[axis]);
  } else {
    if (max_signed <= 0)
      minimum = input_minimum_00f5c280[axis];
    if (max_signed > 0 || static_cast<std::int32_t>(minimum) > 0) {
      minimum = input_minimum_00f5c280[axis];
      narrow_span = static_cast<std::int32_t>(maximum - minimum) < 32;
    } else {
      narrow_span =
          small_axis_span(static_cast<std::int32_t>(minimum - maximum),
                          input_center_00f5c300[axis]);
    }
  }
  if (sample == 0xffffffffu || narrow_span) {
    input_samples_00f5c488[axis] = 0;
    return;
  }
  const auto low = input_low_limit_00f5c2c0[axis];
  if (static_cast<std::int32_t>(sample) < static_cast<std::int32_t>(low))
    sample = low;
  const auto high = input_high_limit_00f5c380[axis];
  if (static_cast<std::int32_t>(sample) > static_cast<std::int32_t>(high))
    sample = high;
  const auto quadratic = input_quadratic_00f5c3c4[axis];
  const auto linear = input_linear_00f5c404[axis];
  const auto constant = input_constant_00f5c444[axis];
  const auto result = evaluate_axis_curve(
      static_cast<std::int32_t>(sample), axis_float(quadratic),
      axis_float(linear), axis_float(constant));
  input_samples_00f5c488[axis] = axis_bits(result);
  const bool flip = (input_curve_mask_00f5c3c0 &
                     (1u << (static_cast<unsigned>(axis) & 31))) != 0;
  if (flip) {
    const auto center = input_center_00f5c300[axis];
    if (axis_magnitude(maximum - center) < axis_magnitude(minimum - center)) {
      input_samples_00f5c488[axis] = axis_bits(reverse_axis_value(result));
    }
  }
  const auto output = axis_float(input_samples_00f5c488[axis]);
  if (output > 1.0f)
    input_samples_00f5c488[axis] = 0x3f800000;
  else if (output < (flip ? 0.0f : -1.0f))
    input_samples_00f5c488[axis] = flip ? 0u : 0xbf800000u;
}

void __cdecl input_calibrate_axis_005d0550(std::int32_t axis) {
  auto minimum = input_minimum_00f5c280[axis];
  auto maximum = input_maximum_00f5c340[axis];
  auto low = axis_limit(minimum, maximum - minimum, false);
  input_low_limit_00f5c2c0[axis] = low;

  maximum = input_maximum_00f5c340[axis];
  minimum = input_minimum_00f5c280[axis];
  const auto center = input_center_00f5c300[axis];
  auto upper_limit = axis_limit(maximum, maximum - minimum, true);
  input_high_limit_00f5c380[axis] = upper_limit;

  auto curve = fit_axis_curve(low, center, upper_limit);
  input_quadratic_00f5c3c4[axis] = axis_bits(curve.quadratic);
  input_linear_00f5c404[axis] = axis_bits(curve.linear);
  input_constant_00f5c444[axis] = axis_bits(curve.constant);
  const auto bit = 1u << (static_cast<unsigned>(axis) & 31);
  const auto negative_slope_at = [&](const float *upper) {
    const auto quadratic = axis_float(input_quadratic_00f5c3c4[axis]);
    const auto linear = axis_float(input_linear_00f5c404[axis]);
    return negative_axis_slope(quadratic, linear, low, upper);
  };
  const bool negative_slope =
      negative_slope_at(nullptr) || negative_slope_at(&curve.rounded_high);
  if (!negative_slope) {
    input_curve_mask_00f5c3c0 &= ~bit;
  } else {
    const bool move_low =
        right_span_is_longer(curve.center_from_low, curve.center_from_high);
    input_curve_mask_00f5c3c0 |= bit;
    const auto current_center = input_center_00f5c300[axis];
    if (move_low) {
      low = axis_limit(current_center,
                       input_maximum_00f5c340[axis] - current_center, false);
      input_low_limit_00f5c2c0[axis] = low;
    } else {
      upper_limit = axis_limit(
          current_center, current_center - input_minimum_00f5c280[axis], true);
      input_high_limit_00f5c380[axis] = upper_limit;
      curve.rounded_high = round_axis_limit(upper_limit);
    }
    const auto line = fit_axis_line(low, curve.rounded_high);
    input_quadratic_00f5c3c4[axis] = 0;
    input_linear_00f5c404[axis] = axis_bits(line.linear);
    input_constant_00f5c444[axis] = axis_bits(line.constant);
  }
  input_update_axis_005cffe0(axis);
}

std::uint32_t __thiscall PlatformInputContext::add_device_005d1f60(
    void *device) {
  const auto index = count;
  if (index >= 8 || devices[index].initialize_005d2220(device) != 1)
    return 0;
  count = count + 1;
  return 1;
}

// The matched Main methods access only the supplied device record.
std::uint32_t __thiscall PlatformInputDevice::initialize_005d2220(
    void *device) {
  return reinterpret_cast<core::PlatformInputDevice &>(*this)
      .initialize_005d2710(device);
}

void __thiscall PlatformInputContext::refresh_005d2180(std::uint32_t mask) {
  const auto tick = interrupt_count_005f77e0();
  if (tick == last_poll_tick)
    return;
  auto device_count = count;
  for (std::uint32_t i = 0; i < device_count; ++i) {
    reinterpret_cast<core::PlatformInputDevice &>(devices[i])
        .poll_005d2a20(mask);
    device_count = count;
  }
  if (device_count == 0 && windows_version_005cf9c2() >= 3) {
    joyGetPos(0, &legacy_joysticks[0]);
    joyGetPos(1, &legacy_joysticks[1]);
  }
  last_poll_tick = tick;
}

void __thiscall PlatformInputContext::query_axes_005d2070(std::uint32_t *output,
                                                          std::uint32_t mask) {
  refresh_005d2180(mask);
  auto *const selected = static_cast<volatile std::uint32_t *>(output);
  for (unsigned i = 0; i < 32; ++i)
    if (mask & (1u << i))
      selected[i] = 0xffffffffu;
  auto device_count = count;
  for (std::uint32_t i = 0; i < device_count; ++i) {
    reinterpret_cast<core::PlatformInputDevice &>(devices[i])
        .read_axes_005d2a80(output, mask);
    device_count = count;
  }
  if (device_count == 0 && windows_version_005cf9c2() >= 3) {
    const volatile auto *const legacy = legacy_joysticks;
    const auto first_x = legacy[0].wXpos;
    const auto first_y = legacy[0].wYpos;
    const auto second_x = legacy[1].wXpos;
    selected[0] = first_x;
    const auto second_y = legacy[1].wYpos;
    selected[1] = first_y;
    selected[2] = second_x;
    selected[3] = second_y;
  }
}

std::uint32_t __thiscall PlatformInputContext::query_buttons_005d2110(
    std::uint32_t mask) {
  refresh_005d2180(mask);
  std::uint32_t result = 0;
  auto device_count = count;
  for (std::uint32_t i = 0; i < device_count; ++i) {
    result |= reinterpret_cast<core::PlatformInputDevice &>(devices[i])
                  .read_buttons_005d2ae0(mask);
    device_count = count;
  }
  if (device_count == 0 && windows_version_005cf9c2() >= 3) {
    const volatile auto *const legacy = legacy_joysticks;
    const auto second = legacy[1].wButtons;
    const auto first = legacy[0].wButtons;
    result |= ((second & 15) << 4) | (first & 15);
  }
  return result;
}

void __thiscall PlatformInputContext::prepare_005d1fb0() {
  std::uint32_t axes = 0;
  std::uint32_t buttons = 0;
  static_assert(sizeof(PlatformInputDevice) ==
                sizeof(core::PlatformInputDevice));
  // These routines only use the supplied device record and masks.
  for (std::uint32_t i = 0; i < count; ++i)
    reinterpret_cast<core::PlatformInputDevice &>(devices[i])
        .calibrate_005d27b0(&axes, &buttons);
  for (std::uint32_t i = 0; i < count; ++i)
    reinterpret_cast<core::PlatformInputDevice &>(devices[i])
        .begin_poll_005d2920(&buttons);
}

void __thiscall PlatformInputDevice::release_005d24f0() {
  if (auto *device = native_interface) {
    using Unacquire = HRESULT(WINAPI *)(void *);
    reinterpret_cast<Unacquire>(methods(device)[8])(device);
    release_input_interface(device);
    native_interface = nullptr;
  }
  axis_count = 0;
  axes_prepared = 0;
  buttons_prepared = 0;
}

void __thiscall PlatformInputContext::release_005d2030() {
  for (std::uint32_t i = 0; i < count; ++i)
    devices[i].release_005d24f0();
  count = 0;
}

std::uint32_t __cdecl configure_input_device_005d18c0(void *device) {
  auto *table = methods(device);
  using Cooperative = HRESULT(WINAPI *)(void *, HWND, DWORD);
  if (reinterpret_cast<Cooperative>(table[13])(device, main_window_005f4bc0(),
                                               0x15) != 0)
    return 0;
  using Format = HRESULT(WINAPI *)(void *, const _DIDATAFORMAT *);
  // Server 0061B610 and Main 0061BB00 have the same descriptor and GUID values.
  if (reinterpret_cast<Format>(methods(device)[11])(
          device, &core::input_joystick_format_0061bb00) != 0)
    return 0;
  using Unacquire = HRESULT(WINAPI *)(void *);
  reinterpret_cast<Unacquire>(methods(device)[8])(device);
  using Property = HRESULT(WINAPI *)(void *, std::uintptr_t, const void *);
  const auto set_property = [device](std::uintptr_t property,
                                     const void *value) {
    return reinterpret_cast<Property>(methods(device)[6])(device, property,
                                                          value);
  };
  std::uint32_t range[] = {0x18, 0x10, 0, 1, 0x3e8, 0x61a8};
  for (std::uint32_t offset = 0; offset != 32; offset += 4) {
    range[2] = offset;
    const auto result = set_property(4, range);
    if (result != 0 && static_cast<std::uint32_t>(result) != 0x80070002u)
      return 0;
  }
  const std::uint32_t mode[] = {0x14, 0x10, 0, 0, 1};
  if (set_property(10, mode) < 0)
    return 0;
  using Acquire = HRESULT(WINAPI *)(void *);
  return reinterpret_cast<Acquire>(methods(device)[7])(device) == 0;
}

BOOL WINAPI input_enumeration_005d1800(const void *record, void *) {
  if (!record)
    return 1;
  GUID instance;
  std::memcpy(&instance, static_cast<const std::uint8_t *>(record) + 4,
              sizeof instance);
  auto *input = input_direct_interface_00f5d8b8;
  void *device = nullptr;
  using Create = HRESULT(WINAPI *)(void *, const GUID *, void **, void *);
  if (reinterpret_cast<Create>(methods(input)[3])(input, &instance, &device,
                                                  nullptr) != 0)
    return 1;
  void *extended = nullptr;
  using Query = HRESULT(WINAPI *)(void *, const GUID *, void **);
  if (reinterpret_cast<Query>(methods(device)[0])(
          device, &core::input_device_iid_006fb700, &extended) == 0 &&
      configure_input_device_005d18c0(extended) == 1 &&
      input_context_00f5c578.add_device_005d1f60(extended) == 0) {
    release_input_interface(extended);
  }
  if (device)
    release_input_interface(device);
  return 1;
}

void __cdecl input_query_axes_005d1b00(std::uint32_t *centers,
                                       std::uint32_t mask) {
  if (input_direct_mode_00f5d8b4) {
    input_context_00f5c578.query_axes_005d2070(centers, mask);
    return;
  }
  unsigned long bytes;
  if (input_nt_driver_00f5d8b6) {
    input_driver()->DeviceIoControl(0x80002004, &mask, 4, &centers, 4, &bytes);
  } else {
    std::uint32_t request[27];
    request[4] = 1;
    request[5] = mask;
    request[7] = reinterpret_cast<std::uintptr_t>(centers);
    if (!input_driver()->DeviceIoControl(1, request, 0x6c, request, 0x6c,
                                         &bytes))
      input_driver()->CloseHandle();
  }
}

std::uint32_t __cdecl input_query_buttons_005d1bb0() {
  if (input_direct_mode_00f5d8b4)
    return input_context_00f5c578.query_buttons_005d2110(0xffffffffu);
  unsigned long bytes;
  std::uint32_t output;
  if (input_nt_driver_00f5d8b6) {
    std::uint32_t input = 0;
    std::uint32_t response = 0;
    input_driver()->DeviceIoControl(0x80002008, &input, 4, &response, 4,
                                    &bytes);
    output = response;
  } else {
    std::uint32_t request[27]{};
    request[4] = 2;
    if (!input_driver()->DeviceIoControl(1, request, 0x6c, request, 0x6c,
                                         &bytes))
      input_driver()->CloseHandle();
    output = request[7];
  }
  return output;
}

void __cdecl input_reset_005d01a0() {
  if (!platform_active_00f5c560)
    return;
  input_sample_tick_00f5c4c8 = 0;
  input_start_tick_00f5c514 = input_query_buttons_005d1bb0();
  input_buttons_00f5c558 = 0;
  input_button_changes_00f5c55c = 0;
  input_previous_buttons_00f5c510 = 0;
}

void __cdecl platform_initialize_005d0460() {
  for (auto &center : input_raw_centers_00f5c4d0)
    center = 0xffffffffu;
  input_count_00f5c278 = 0;
  input_mask_00f5c27c = 0;
  input_query_axes_005d1b00(input_raw_centers_00f5c4d0, 0xffff);
  std::uint32_t count = 0;
  std::uint32_t mask = 0;
  for (std::uint32_t i = 0; i != 16; ++i) {
    const auto center = input_raw_centers_00f5c4d0[i];
    input_minimum_00f5c280[i] = 0;
    input_low_limit_00f5c2c0[i] = 0;
    input_center_00f5c300[i] = 0;
    input_maximum_00f5c340[i] = 0;
    input_high_limit_00f5c380[i] = 0;
    input_quadratic_00f5c3c4[i] = 0;
    input_linear_00f5c404[i] = 0;
    input_constant_00f5c444[i] = 0;
    input_samples_00f5c488[i] = 0;
    if (center == 0xffffffffu)
      continue;
    input_center_00f5c300[count] = center;
    input_axis_indices_00f5c518[count] = i;
    mask |= 1u << i;
    input_minimum_00f5c280[count] = center - 1;
    input_maximum_00f5c340[count] = input_center_00f5c300[count] + 1;
    input_calibrate_axis_005d0550(count);
    ++count;
  }
  input_count_00f5c278 = count;
  input_mask_00f5c27c = mask;
  input_curve_mask_00f5c3c0 = 0;
  input_reset_005d01a0();
}

void __cdecl platform_option_005d16b0(std::uint8_t direct) {
  input_direct_mode_00f5d8b4 = direct;
  if (direct) {
    if (DirectInputCreateA(
            application_instance_005f4bd0(), 0x700,
            const_cast<void **>(&input_direct_interface_00f5d8b8),
            nullptr) == 0) {
      auto *input = input_direct_interface_00f5d8b8;
      using Enumerate = HRESULT(WINAPI *)(
          void *, DWORD, decltype(&input_enumeration_005d1800), void *, DWORD);
      if (reinterpret_cast<Enumerate>(methods(input)[4])(
              input, 4, input_enumeration_005d1800, nullptr, 1) == 0)
        input_context_00f5c578.prepare_005d1fb0();
    }
  } else {
    ::fileChDir(::fileGetHomeDir());
    const bool nt = server_windows_version_006e8534() != 1;
    if (input_driver()->CreateFileA(nt ? "\\\\.\\PAPYJOY"
                                       : "\\\\.\\vjoy.vxd")) {
      input_nt_driver_00f5d8b6 = nt;
      std::uint32_t centers[16]{};
      input_query_axes_005d1b00(centers, 1);
      const std::uint32_t first = centers[0];
      if (first == 0xffffffffu) {
        unsigned long bytes;
        if (input_nt_driver_00f5d8b6) {
          std::uint32_t input = 0x209;
          std::uint32_t output;
          input_driver()->DeviceIoControl(0x8000200c, &input, 4, &output, 4,
                                          &bytes);
        } else {
          std::uint32_t request[27];
          request[4] = 3;
          request[5] = 0x209;
          input_driver()->DeviceIoControl(1, request, 0x6c, request, 0x6c,
                                          &bytes);
        }
      }
    }
  }
  input_initialized_00f5d8b5 = 1;
}

void __cdecl platform_shutdown_005d1ab0() {
  if (!input_direct_mode_00f5d8b4) {
    input_driver()->CloseHandle();
  } else {
    input_context_00f5c578.release_005d2030();
    if (auto *input = input_direct_interface_00f5d8b8) {
      release_input_interface(input);
      input_direct_interface_00f5d8b8 = nullptr;
    }
  }
  input_initialized_00f5d8b5 = 0;
}

// Server 005CFF00 and 005CFF20. Publish the active byte after option setup.
void __cdecl begin_005cff00(std::int32_t option) {
  platform_option_005d16b0(option == 1);
  platform_active_00f5c560 = 1;
  platform_initialize_005d0460();
}

void __cdecl end_005cff20() {
  platform_active_00f5c560 = 0;
  platform_shutdown_005d1ab0();
}

// Server 004415E0 uses the canonical, byte-identical bounded copy.
void __cdecl renderer_filename_004415e0(char *output, std::uint32_t capacity) {
  if (!output)
    return;
  if (capacity < 256) {
    *output = '\0';
  } else {
    core::copy_n_006c4b00(output, renderer_filename_0072b6f8, capacity - 1);
    output[capacity - 1] = '\0';
  }
}

// Server 005D2F50. The auxiliary object must be released before unloading.
std::int32_t __cdecl unbind_renderer_005d2f50() {
  if (auto *auxiliary = renderer_auxiliary_00f5d8c8) {
    using Release = void(__thiscall *)(void *);
    auto **const methods = *static_cast<void ***>(auxiliary);
    reinterpret_cast<Release>(methods[1])(auxiliary);
  }
  renderer_auxiliary_00f5d8c8 = nullptr;
  if (auto *module = renderer_module_00f5d8bc) {
    using Unbind = void(__cdecl *)();
    if (const auto unbind = GetProcAddress(module, "rendererUnbind")) {
      reinterpret_cast<Unbind>(unbind)();
    }
    FreeLibrary(renderer_module_00f5d8bc);
  }
  renderer_00f5d8e4 = nullptr;
  renderer_module_00f5d8bc = nullptr;
  renderer_window_00f5d8c0 = nullptr;
  return 1;
}

// Server 005D2C90.
std::int32_t __cdecl bind_renderer_005d2c90(const char *path) {
  if (renderer_00f5d8e4)
    return 0;
  renderer_context_00f5d8c4 = nullptr;
  renderer_auxiliary_00f5d8c8 = nullptr;
  renderer_surface_00f5d8cc = nullptr;
  renderer_module_00f5d8bc = LoadLibraryA(path);
  if (auto *module = renderer_module_00f5d8bc) {
    using Bind = std::int32_t(__cdecl *)(void **);
    if (const auto bind = GetProcAddress(module, "rendererBind")) {
      if (reinterpret_cast<Bind>(bind)(&renderer_00f5d8e4) == 1)
        return 1;
    }
  }
  unbind_renderer_005d2f50();
  return 0;
}

std::int32_t __cdecl compare_strings_006c6040(const char *, const char *);
void __cdecl task_begin_005f7b10();
void __cdecl task_end_005f8000();
using TaskFunction = void(__cdecl *)();
void __cdecl task_start_005f8070(TaskFunction first, TaskFunction second,
                                 TaskFunction third, std::int32_t rate,
                                 bool option);
void __cdecl task_callback_0057db80();
void __cdecl task_callback_00546a90();
void __cdecl request_launch_005f4c30(const char *, const char *, std::int32_t);

extern std::uint8_t server_zero_state_00760000[0x84f000];
int __cdecl crt_uppercase_006c6712(int);
core::background_queue::Callback volatile game_background_bind_queue_0074cb60 =
    core::background_queue::dispatch<server_zero_state_00760000, 0x00760000, 0,
                                     crt_uppercase_006c6712>;

namespace {

constexpr std::uint8_t *game_zero_cell(std::uint32_t address) {
  return server_zero_state_00760000 + (address - 0x00760000);
}

#pragma pack(push, 1)
struct PackedBackgroundWord {
  std::uint32_t value;
};
#pragma pack(pop)

volatile PackedBackgroundWord &background_word(std::uint8_t *address) {
  return *reinterpret_cast<volatile PackedBackgroundWord *>(address);
}

auto &primary_voice_channel() {
  return *reinterpret_cast<core::background_detail::VoiceChannel *>(
      game_zero_cell(0x00e7c2f0));
}

auto &primary_voice_header() {
  return *reinterpret_cast<core::background_detail::VoiceHeaderSlot *>(
      game_zero_cell(0x00e7c7d9));
}

} // namespace

bool __cdecl attach_primary_voice_005afe80(const char *product,
                                           const char *instance) {
  return core::background_detail::attach_primary_voice(
      primary_voice_channel(), primary_voice_header(), product, instance);
}

bool __cdecl primary_voice_connected_005b0050() {
  return primary_voice_channel().begun != nullptr;
}

std::uint8_t __cdecl primary_voice_sender_active_005b0060() {
  return primary_voice_header().view->sender_active;
}

void __cdecl close_primary_voice_005b0070() {
  core::background_detail::close_primary_voice(primary_voice_channel(),
                                               primary_voice_header());
}

// Server 005F5A90 returns the supplied subrecord in EAX.
__declspec(noinline) void *__cdecl
set_model_aux_value_005f5a90(std::uint8_t *subrecord) {
  background_word(subrecord + 0x1a0).value = 1;
  return subrecord;
}

// Server 0059F5A0 takes the slot in ECX and returns the subrecord address.
__declspec(noinline) void *__fastcall reset_model_aux_0059f5a0(void *record) {
  auto *const slot = static_cast<std::uint8_t *>(record);
  background_word(slot + 0x278).value = 0x3f800000;
  background_word(slot + 0xc8).value = 0;
  background_word(slot + 0x320).value = 0;
  background_word(slot + 0x31c).value = 0;
  background_word(slot + 0x324).value = 0;
  background_word(slot + 0x268).value = 0;
  return set_model_aux_value_005f5a90(slot + 0xcc);
}

// Server 00500F90: callers test AL; the recording stage is packed.
std::uint8_t __cdecl recording_active_00500f90() {
  return *static_cast<const volatile std::uint8_t *>(
             game_zero_cell(0x00b8e1cc)) != 0 &&
         background_word(game_zero_cell(0x00b8d5fa)).value != 0;
}

void __cdecl background_sleep_005f7aa0();
bool __cdecl server_running_005f77b0();
bool __cdecl foreground_running_005f7790();
void __cdecl drain_task_updates_005f89d0();
bool __cdecl clock_smash_pending_005f7730();
void __cdecl clear_clock_smash_005f7750();
void __cdecl reset_game_background_clock_0055cb70();
std::uint64_t __cdecl expected_task_wake_005f7b00();
std::uint32_t __cdecl interrupt_count_005f77e0();
std::int32_t __cdecl task_get_rate_005f7760();

void __cdecl initialize_game_background_0055cbf0();
void __cdecl update_game_session_0057a6d0();
void __cdecl update_game_background_0055c340();
void __cdecl update_game_background_views_00573f00();
struct StartupRecords;
struct StartupInterface86aea0;
struct StartupInterface76a1b0;
extern StartupRecords *volatile records_interface_00bdfea8;
extern StartupInterface86aea0 *volatile startup_slot_00bdfeb4;
extern float startup_scalar_0074b754;
extern float startup_scalar_0074b758;
std::int32_t __cdecl game_background_phase_0055a0b0();
const std::uint8_t *__cdecl background_configuration_0055a190();
extern StartupInterface76a1b0 *volatile startup_slot_00bdfeac;
void __fastcall
update_background_second_object_0053bf50(StartupInterface76a1b0 *);
void __cdecl publish_game_background_0055cea0();
void __fastcall update_background_state_phase_five_0059b340(
    core::BackgroundStateServicePrefix *);

namespace {

template <class T> T read_record_field(const std::uint8_t *field) {
  T value;
  std::memcpy(&value, field, sizeof value);
  return value;
}

template <class Result, unsigned Offset, class Receiver>
Result record_virtual(Receiver *receiver) {
  using Method = Result(__thiscall *)(Receiver *);
  const auto *const table =
      *reinterpret_cast<const std::uintptr_t *volatile *>(receiver);
  return reinterpret_cast<Method>(table[Offset / 4])(receiver);
}

// 005B0050, 005B0410: shared-memory connection and negotiated message mask.
bool background_record_enabled(std::uint8_t message) {
  if (!primary_voice_connected_005b0050())
    return false;
  if (!background_word(game_zero_cell(0x00e7c6d6)).value && message <= 0x7f)
    return false;
  return *static_cast<const volatile std::uint8_t *>(
             game_zero_cell(0x00e7c6da) + message) &&
         game_background_phase_0055a0b0() >= 4 &&
         game_background_phase_0055a0b0() <= 5;
}

// 005B74F0: advance the shared head after copying the bytes.
void write_background_record_queue(
    volatile network::SharedRingDescriptor &queue, std::int32_t size,
    const void *data, bool notify) {
  const auto capacity = queue.capacity;
  const auto item_size = queue.item_size;
  auto *const storage = queue.storage;
  (void)*queue.tail;
  const auto bytes = size * item_size;
  network::ring_copy_memory_10012e50(storage + *queue.head * item_size, storage,
                                     capacity * item_size, data, data, bytes,
                                     bytes);
  auto *const head = queue.head;
  const auto wrap = queue.capacity;
  auto end = *head + size;
  while (wrap > 0 && end >= wrap)
    end -= wrap;
  *head = end;
  if (notify) {
    if (const auto event = queue.data_event)
      SetEvent(event);
  }
}

template <class Packet>
bool enqueue_background_record(std::uint8_t message, const Packet &packet) {
  auto &queue = *reinterpret_cast<volatile network::SharedRingDescriptor *>(
      game_zero_cell(0x00e7c6b0));
  constexpr auto size = static_cast<std::int32_t>(sizeof(Packet));
  constexpr std::int32_t header_size = 4;
  const auto header = (static_cast<std::uint32_t>(size) << 16) | message;
  const auto capacity = queue.capacity;
  const auto tail = *queue.tail;
  const auto head = *queue.head;
  if (network::ring_available_indices_10012e30(head, tail, capacity) <
      size + header_size) {
    *queue.overflow = 1;
    if (const auto event = queue.overflow_event)
      SetEvent(event);
    return false;
  }
  write_background_record_queue(queue, header_size, &header, false);
  write_background_record_queue(queue, size, &packet, true);
  return true;
}

struct BackgroundRecordSummary {
  std::int32_t session, session_count, session_kind, stage, environment_mode;
  float time, environment_time;
  std::int32_t lap_limit;
};
static_assert(sizeof(BackgroundRecordSummary) == 0x20);

struct PublishedResultRow {
  std::uint32_t driver, time_bits, value_10, next_10, value_6, next_6;
};
static_assert(sizeof(PublishedResultRow) == 0x18);

struct BackgroundRecordResults {
  std::uint32_t flags;
  std::int32_t session;
  std::uint8_t race_totals[0x14];
  PublishedResultRow overall;
  PublishedResultRow drivers[48];
};
static_assert(sizeof(BackgroundRecordResults) == 0x4b4 &&
              offsetof(BackgroundRecordResults, overall) == 0x1c &&
              offsetof(BackgroundRecordResults, drivers) == 0x34);

// 0053AAF0: widen the driver byte and four packed counters, keeping raw time
// bits.
PublishedResultRow expand_background_result(const std::uint8_t *source) {
  const auto packed = read_record_field<std::uint32_t>(source + 4);
  const auto driver = source[9];
  return {driver == 0xff ? 0xffffffffu : driver,
          read_record_field<std::uint32_t>(source),
          packed & 0x3ff,
          (packed >> 10) & 0x3ff,
          (packed >> 20) & 0x3f,
          packed >> 26};
}

const std::uint8_t *background_record_results_00539370(StartupRecords *records,
                                                       std::int32_t session) {
  return reinterpret_cast<const std::uint8_t *>(
      reinterpret_cast<std::uintptr_t>(records) + 0x2c +
      static_cast<std::uint32_t>(session) * 0x208u);
}

} // namespace

// Server 0053A680.
void __fastcall update_background_records_0053a680(StartupRecords *records) {
  constexpr std::uint8_t message = 0x87;
  if (!background_record_enabled(message))
    return;
  auto *const bytes = reinterpret_cast<std::uint8_t *>(records);
  BackgroundRecordSummary packet{};
  if (record_virtual<std::int32_t, 0x34>(records) != -1) {
    packet.session = record_virtual<std::int32_t, 0x34>(records);
    packet.session_count = record_virtual<std::int32_t, 0x38>(records);
    constexpr std::int32_t kinds[]{1, 0, 2, 3, 4, 5};
    const auto kind = static_cast<std::uint32_t>(
                          record_virtual<std::int32_t, 0x3c>(records)) -
                      2u;
    if (kind < 6)
      packet.session_kind = kinds[kind];
    const auto stage = record_virtual<std::int32_t, 0x40>(records);
    if (stage >= 1 && stage <= 6)
      packet.stage = stage;
    const auto mode = record_virtual<std::int32_t, 0x34>(startup_slot_00bdfeb4);
    packet.environment_mode = mode == 0 ? 0 : mode == 1 ? 1 : 2;
  }
  auto *const previous = bytes + 0xac972;
  const auto now = record_virtual<double, 0x4c>(records);
  if (!(now > read_record_field<double>(bytes + 0xac969)) &&
      std::memcmp(previous, &packet, sizeof packet) == 0)
    return;

  const auto next_summary =
      packet; // Cache the comparison image, not the augmented packet.
  packet.time = static_cast<float>(record_virtual<double, 0x4c>(records));
  packet.environment_time =
      static_cast<float>(record_virtual<double, 0x30>(startup_slot_00bdfeb4));
  if (record_virtual<std::int32_t, 0x44>(records) == 0x7fff) {
    packet.lap_limit = 0x7fff;
  } else {
    // The pushed scratch address belongs to 00543EF0, not the +30h virtual
    // call.
    const auto *const grid =
        record_virtual<const std::uint8_t *, 0x30>(records_interface_00bdfea8);
    const auto laps = read_record_field<std::uint32_t>(grid + 0x20);
    packet.lap_limit = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(
            record_virtual<std::int32_t, 0x44>(records)) -
        laps);
  }
  if (!enqueue_background_record(message, packet))
    return;
  const auto sent_at = record_virtual<double, 0x4c>(records);
  const double next = sent_at + startup_scalar_0074b754;
  bytes[0xac971] = 1;
  std::memcpy(bytes + 0xac969, &next, sizeof next);
  std::memcpy(previous, &next_summary, sizeof next_summary);
}

// Server 0053A8E0.
void __fastcall publish_background_records_0053a8e0(StartupRecords *records) {
  constexpr std::uint8_t message = 0x89;
  if (!background_record_enabled(message))
    return;
  auto *const bytes = reinterpret_cast<std::uint8_t *>(records);
  auto *const sent = bytes + 0xac99a;
  const auto current = record_virtual<std::int32_t, 0x34>(records);
  std::int32_t session = 0;
  bool completed = false;
  const std::uint8_t *result = nullptr;
  // The inclusive bound is read again at the end of each skipped iteration.
  for (; session <= record_virtual<std::int32_t, 0x34>(records); ++session) {
    if (!bytes[0x1274 + session] || sent[session])
      continue;
    completed = true;
    result = background_record_results_00539370(records, session);
    break;
  }
  if (!result) {
    if (sent[current])
      return;
    const auto now = record_virtual<double, 0x4c>(records);
    if (!(now > read_record_field<double>(bytes + 0xac992)))
      return;
    result = background_record_results_00539370(records, current);
    if (!result)
      return;
    session = current;
  }

  BackgroundRecordResults packet{};
  packet.flags = completed;
  packet.session = session;
  if (read_record_field<std::uint16_t>(background_configuration_0055a190() +
                                       0x6b + session * 8) == 7) {
    packet.flags |= 2;
    std::memcpy(packet.race_totals, result + 0x1f2, sizeof packet.race_totals);
  }
  packet.overall = expand_background_result(result + 0x1e0);
  unsigned row = 0;
  // The packed driver byte terminates the list; 48 is the padding limit.
  for (; result[9] != 0xff; result += 10, ++row)
    packet.drivers[row] = expand_background_result(result);
  for (; row < 48; ++row)
    packet.drivers[row].driver = 0xffffffffu;

  if (!enqueue_background_record(message, packet))
    return;
  if (completed) {
    sent[session] = 1;
  } else {
    const auto sent_at = record_virtual<double, 0x4c>(records);
    const double next = sent_at + startup_scalar_0074b758;
    std::memcpy(bytes + 0xac992, &next, sizeof next);
  }
}

volatile std::uint32_t game_view_interrupt_0075575c = 0x7fffffffu;

namespace {

alignas(4) char game_background_begin_text_0074cf20[4] = "BG";
alignas(4) char game_background_end_text_0074cf24[4] = "BG";

void *background_context() {
  return *reinterpret_cast<void *volatile *>(game_zero_cell(0x00c07204));
}

// Server 0055A0C0 writes and returns the request without changing the phase.
__declspec(noinline) std::int32_t __cdecl
set_game_background_request_0055a0c0(std::int32_t request) {
  background_word(game_zero_cell(0x00c05844)).value =
      static_cast<std::uint32_t>(request);
  return request;
}

} // namespace

// Server 0055A0B0 and 0055A130 read the phase and publish the two wake words.
std::int32_t __cdecl game_background_phase_0055a0b0() {
  return static_cast<std::int32_t>(
      background_word(game_zero_cell(0x00c05840)).value);
}

void __cdecl set_game_wake_0055a130(std::uint64_t wake) {
  background_word(game_zero_cell(0x00c05da2)).value =
      static_cast<std::uint32_t>(wake);
  background_word(game_zero_cell(0x00c05da6)).value =
      static_cast<std::uint32_t>(wake >> 32);
}

// Server 0055A150 returns the two packed wake words in EDX:EAX.
std::uint64_t __cdecl game_wake_0055a150() {
  const auto low = background_word(game_zero_cell(0x00c05da2)).value;
  const auto high = background_word(game_zero_cell(0x00c05da6)).value;
  return (static_cast<std::uint64_t>(high) << 32) | low;
}

// 0055A640 returns the index it writes.
std::int32_t __cdecl set_game_background_index_0055a640(std::int32_t index) {
  background_word(game_zero_cell(0x00c05996)).value =
      static_cast<std::uint32_t>(index);
  return index;
}

// 0055A000 checks view mode (0061EF30) and applies the start or end timer.
void __cdecl set_game_background_phase_0055a000(std::int32_t phase) {
  if (background_word(game_zero_cell(0x00f9bde4)).value == 2u) {
    auto &deadline = background_word(game_zero_cell(0x00f98aec)).value;
    auto &pending =
        *static_cast<volatile std::uint8_t *>(game_zero_cell(0x00f9bded));
    if (phase > 1 && game_background_phase_0055a0b0() <= 1 &&
        is_socket_context_005c2800(background_context()) &&
        context_mode_005c2830(background_context()) != 1) {
      // 00624240.
      deadline = 0x7fffffffu;
      game_view_interrupt_0075575c = interrupt_count_005f77e0();
      pending = 1;
    } else if (phase <= 0 && game_background_phase_0055a0b0() > 0 &&
               (!is_socket_context_005c2800(background_context()) ||
                context_mode_005c2830(background_context()) != 1)) {
      // 00624260.
      const auto rate = static_cast<std::uint32_t>(task_get_rate_005f7760());
      const auto interrupt = interrupt_count_005f77e0();
      pending = 0;
      deadline = interrupt + rate * 8u;
    }
  }
  background_word(game_zero_cell(0x00c05840)).value =
      static_cast<std::uint32_t>(phase);
  background_word(game_zero_cell(0x00c05844)).value = 0;
}

std::int32_t __cdecl background_count_005f77c0();
void __cdecl finish_transition_record_005015f0();
void __cdecl stop_focused_input_effects_005d0420();

// Server 0055BFC0 handles only packets that request a phase transition.
void __cdecl accept_phase_four_transition_0055bfc0(std::uint8_t *packet) {
  if (!(packet[0] & 0x40))
    return;

  if (recording_active_00500f90())
    finish_transition_record_005015f0();

  background_word(game_zero_cell(0x00c06530)).value =
      static_cast<std::uint32_t>(background_count_005f77c0());
  const auto request = static_cast<std::int32_t>(
      background_word(game_zero_cell(0x00c05844)).value);
  set_game_background_phase_0055a000(5);
  set_game_background_request_0055a0c0(request);

  if (request == 3) {
    auto *const transition =
        static_cast<std::uint8_t *>(active_model_transition_0055a120());
    background_word(game_zero_cell(0x00c07054)).value =
        background_word(transition + 4).value;
  }
  auto *const transition =
      static_cast<std::uint8_t *>(active_model_transition_0055a120());
  background_word(transition).value = 0;
  stop_focused_input_effects_005d0420();
}

void __cdecl
register_task_communication_005f7590(const core::TaskCommunication *);
void __cdecl report_context_status_005c2c00(void *, std::int32_t, const char *);
void __cdecl reset_background_interfaces_00538bf0();
void __cdecl finalize_background_interfaces_00538d40();
void __fastcall release_session_transition_00568740(void *);
std::uint32_t __fastcall set_recording_transition_00568820(void *, void *,
                                                           std::uint32_t,
                                                           std::uint32_t,
                                                           float);
void __cdecl stop_recording_00501640();
void __cdecl set_recording_mode_00502660(std::int32_t);
void __cdecl shutdown_recording_00500240();
std::uint32_t __cdecl reset_recording_00500fb0();
bool __cdecl recording_ready_00500310();
bool __cdecl recording_playing_00501f70();
void __cdecl change_recording_playback_00501fb0(float, std::int32_t,
                                                std::int32_t);
void __cdecl release_session_runtime_005737e0();
void __cdecl clear_replay_ambient_00592f80();
void __cdecl flush_replay_effects_005ae0e0();
void __cdecl prune_registered_audio_voices_004ee730();
void __cdecl release_track_foreground_005736d0(void *, void *);
void __cdecl release_track_models_00525380();
void __cdecl release_track_sections_00598070(std::int32_t);
void __cdecl finish_track_render_state_005b53e0();
void __cdecl release_track_camera_00567910();
void __cdecl release_track_paths_0050cb60();
void __cdecl release_track_chassis_00550190();
void __cdecl release_track_0050f2d0();
void __cdecl configure_renderer_ec_005d2fb0(std::uint32_t, std::uint32_t);
void __cdecl clear_cars_0056c380();
void __cdecl release_foreground_drivers_0042b1a0(void *, void *);
void __cdecl request_foreground_action_005f74b0(RtsForegroundAction, void *,
                                                void *);
void __cdecl remove_remote_recorded_model_005a9f30(unsigned);
void __cdecl unlink_client_model_00563240(void *);
void __fastcall end_model_bank_session_00578140(void *);
void __cdecl stop_recording_session_models_00550520();
std::uint8_t __cdecl model_frame_enabled_00551390();
bool __cdecl in_background_005f8380();
struct StartupBackground;
extern StartupBackground *volatile background_interface_00bdfeb0;
void __cdecl destroy_serial_socket_005ca9d0(void *);
void __cdecl destroy_tapi_connection_005c85d0(void *);
void __cdecl end_game_task_updates_0056f5e0();

// Server 005C2F90, 005C23D0 and 005C2940. All words in a context are packed.
void __cdecl set_context_state_005c2f90(std::uint8_t *context,
                                        std::uint32_t state) {
  background_word(context + 1).value = state;
  background_word(context + 5).value = 0;
}

void __cdecl release_primary_context_005c23d0(void *context) {
  auto *bytes = static_cast<volatile std::uint8_t *>(context);
  bytes[0] = 0;
  background_word(static_cast<std::uint8_t *>(context) + 9).value = 0;
}

void *__cdecl context_socket_005c2940(const void *context) {
  void *socket;
  std::memcpy(&socket, static_cast<const std::uint8_t *>(context) + 9,
              sizeof socket);
  return socket;
}

// Server 005C2420 reports once, then requests closure at 005C27F0.
void __cdecl close_primary_context_005c2420(void *context) {
  auto &requested = static_cast<volatile std::uint8_t *>(context)[0x24];
  if (requested == 0)
    report_context_status_005c2c00(context, 0x403, nullptr);
  requested = 1;
}

std::int32_t __cdecl communication_query_005c2d30();
void __cdecl primary_first_tick_005ccfc0();
void __cdecl alternative_second_tick_005cd130();
void __cdecl alternative_first_tick_005cd0a0();
void __cdecl primary_second_tick_005cd030();

// Server 005C2070 installs the five callbacks only after all rows are clear.
void __cdecl begin_network_contexts_005c2070() {
  static const core::TaskCommunication network_communication_0075208c{{
      reinterpret_cast<void *>(communication_query_005c2d30),
      reinterpret_cast<void *>(primary_first_tick_005ccfc0),
      reinterpret_cast<void *>(alternative_second_tick_005cd130),
      reinterpret_cast<void *>(alternative_first_tick_005cd0a0),
      reinterpret_cast<void *>(primary_second_tick_005cd030),
  }};
  const auto limit = channel_limit_007520a0;
  if (limit < 1)
    channel_limit_007520a0 = 1;
  else if (limit > 0x30)
    channel_limit_007520a0 = 0x30;
  for (auto &context : socket_contexts_00f0c708) {
    set_context_state_005c2f90(context, 0);
    release_primary_context_005c23d0(context);
  }
  *static_cast<volatile std::uint8_t *>(game_zero_cell(0x00f44f48)) = 1;
  register_task_communication_005f7590(&network_communication_0075208c);
}

// Server 005C20E0 unregisters communication before clearing the 44 rows.
void __cdecl end_network_contexts_005c20e0() {
  register_task_communication_005f7590(nullptr);
  for (auto &context : socket_contexts_00f0c708) {
    set_context_state_005c2f90(context, 0);
    release_primary_context_005c23d0(context);
  }
  *static_cast<volatile std::uint8_t *>(game_zero_cell(0x00f44f48)) = 0;
}

// Server 005CE9C0 updates the same file-backed settings used by the CRT profile
// records.
void __cdecl configure_loopback_005ce9c0() {
  auto &server_frequency = loopback_defaults_00752ef4[0];
  if (static_cast<std::int32_t>(server_frequency) < 1)
    server_frequency = 1;
  auto &server_size = loopback_defaults_00752ef4[1];
  const auto server_bytes = server_size;
  if (server_bytes < 20)
    server_size = 20;
  else if (server_bytes > 0x404)
    server_size = 0x404;

  auto &client_frequency = loopback_defaults_00752ef4[2];
  if (static_cast<std::int32_t>(client_frequency) < 1)
    client_frequency = 1;
  auto &client_size = loopback_defaults_00752ef4[3];
  const auto client_bytes = client_size;
  auto &client_live =
      *static_cast<volatile std::uint8_t *>(game_zero_cell(0x00f5b2a1));
  auto &server_live =
      *static_cast<volatile std::uint8_t *>(game_zero_cell(0x00f5b929));
  auto &started =
      *static_cast<volatile std::uint8_t *>(game_zero_cell(0x00f5b9ba));
  if (client_bytes < 20) {
    client_size = 20;
    client_live = 0;
    server_live = 0;
    started = 1;
    return;
  }
  if (client_bytes > 0x214)
    client_size = 0x214;
  started = 1;
  client_live = 0;
  server_live = 0;
}

// Server 005C3060. The loopback and TCP cases clear the live byte.
void __cdecl release_client_transport_005c3060(void *socket) {
  auto *bytes = static_cast<std::uint8_t *>(socket);
  const auto kind = *static_cast<const volatile std::uint32_t *>(socket);
  switch (kind) {
  case 1:
  case 2: {
    auto *data = reinterpret_cast<volatile std::uint8_t *>(
        background_word(bytes + 8).value);
    data[kind == 1 ? 0x631 : 0xf4] = 0;
    return;
  }
  case 3:
    destroy_serial_socket_005ca9d0(socket);
    return;
  case 4:
    destroy_tapi_connection_005c85d0(socket);
    return;
  }
}

namespace {

template <class T> volatile T &field(void *base, unsigned offset) {
  return *reinterpret_cast<volatile T *>(static_cast<std::uint8_t *>(base) +
                                         offset);
}

using ModelTypeNode = core::SessionModelTypeNode;
using DeleteModel = void(__thiscall *)(void *, std::uint32_t);

// Server 00547990 returns a node to the live pool head.
void return_model_type_node_00547990(ModelTypeNode *node) {
  auto *const head =
      field<ModelTypeNode *volatile *>(game_zero_cell(0x00bf2a44), 0);
  node->first = *head;
  *head = node;
}

// Server 004347E0 reads the second child after returning the first one.
void release_model_type_tree(ModelTypeNode *node) {
  if (auto *first = node->first)
    release_model_type_tree(first);
  if (auto *second = node->second)
    release_model_type_tree(second);
  return_model_type_node_00547990(node);
}

// Server 00434730. Only slot zero owns a tree.
void clear_server_model_types_00434730() {
  auto *slots =
      reinterpret_cast<ModelTypeNode *volatile *>(game_zero_cell(0x0088f500));
  for (unsigned i = 0; i != 6; ++i) {
    auto *node = slots[i];
    if (i == 0 && node)
      release_model_type_tree(node);
    slots[i] = nullptr;
  }
}

// Server 00433660 differs from Main only in the two calls to this pool-pop
// leaf.
ModelTypeNode *allocate_model_type_node(std::uint32_t result) {
  auto *const head =
      field<ModelTypeNode *volatile *>(game_zero_cell(0x00bf2a44), 0);
  auto *const node = *head;
  if (!node)
    return nullptr;
  *head = node->first;
  node->first = nullptr;
  node->second = nullptr;
  node->mode = 0xffffffffu;
  node->index = 0xffffffffu;
  node->threshold = 0;
  node->result = result;
  return node;
}

ModelTypeNode *load_session_model_types_00433660() {
  ModelTypeNode *leaves[11];
  ModelTypeNode *branches[10];
  unsigned leaf_count = 0;
  for (; leaf_count != 11; ++leaf_count) {
    auto *const node = allocate_model_type_node(leaf_count);
    if (!node) {
      for (unsigned i = 0; i != leaf_count; ++i)
        return_model_type_node_00547990(leaves[i]);
      return nullptr;
    }
    leaves[leaf_count] = node;
  }
  for (unsigned i = 0; i != 10; ++i) {
    auto *const node = allocate_model_type_node(i);
    if (!node) {
      for (unsigned j = 0; j != i; ++j)
        return_model_type_node_00547990(branches[j]);
      for (auto *leaf : leaves)
        return_model_type_node_00547990(leaf);
      return nullptr;
    }
    branches[i] = node;
  }
  const auto wire = [](ModelTypeNode *node, ModelTypeNode *first,
                       ModelTypeNode *second, std::uint32_t index,
                       std::uint32_t threshold) {
    node->first = first;
    node->second = second;
    node->result = 0xffffffffu;
    node->mode = 0;
    node->index = index;
    node->threshold = threshold;
  };
  wire(branches[9], branches[2], branches[8], 0, 0x3f4ccccd);
  wire(branches[8], branches[3], branches[7], 0, 0xbfc00000);
  wire(branches[3], leaves[10], branches[4], 2, 0x3f000000);
  wire(branches[4], leaves[7], leaves[8], 1, 0);
  wire(branches[2], leaves[0], branches[1], 1, 0x3f400000);
  wire(branches[1], branches[0], leaves[1], 1, 0xbf400000);
  wire(branches[0], leaves[4], leaves[5], 2, 0x3e4ccccd);
  wire(branches[7], leaves[2], branches[6], 1, 0x3f400000);
  wire(branches[6], branches[5], leaves[3], 1, 0xbf400000);
  wire(branches[5], leaves[9], leaves[6], 2, 0x3e4ccccd);
  return branches[9];
}

} // namespace

// Server 00433610 publishes one shared tree to the six descriptor kinds.
std::uint32_t __cdecl prepare_session_model_type_00433610(std::uint32_t kind) {
  auto *const slots =
      reinterpret_cast<ModelTypeNode *volatile *>(game_zero_cell(0x0088f500));
  if (slots[kind])
    return 1;
  auto *const tree = load_session_model_types_00433660();
  slots[kind] = tree;
  if (!tree)
    return 0;
  for (unsigned i = 0; i != 6; ++i) {
    if (i != kind)
      slots[i] = slots[kind];
  }
  return 1;
}

namespace {

bool drop_model_reference(void *model) {
  auto &count = field<std::uint32_t>(model, 0x3c);
  const auto remaining = count - 1u;
  count = remaining;
  if (static_cast<std::int32_t>(remaining) > 0)
    return false;
  field<DeleteModel>(field<void *>(model, 0), 0)(model, 1);
  return true;
}

} // namespace

// Server 00432D30 releases the parts from last to first.
void __cdecl release_selected_session_model_00432d30() {
  auto &selected_slot = field<void *>(game_zero_cell(0x00893800), 0);
  auto *selected = selected_slot;
  if (!selected)
    return;
  auto *parts = reinterpret_cast<void *volatile *>(game_zero_cell(0x008937ec));
  for (unsigned remaining = 5; remaining != 0; --remaining) {
    auto &part = parts[remaining - 1];
    if (drop_model_reference(part))
      selected = selected_slot;
    part = nullptr;
  }
  drop_model_reference(selected);
  selected_slot = nullptr;
}

namespace {

// Server 005478B0 is the one-byte CRT exit callback.
__declspec(noinline) void __cdecl finish_model_type_pool_005478b0() {}

using Callback = void(__cdecl *)();

// Server 0059CFD0 is the separate primary-tree callback.
__declspec(noinline) void __cdecl finish_primary_tree_0059cfd0() {}

void ensure_tree_pool(volatile std::uint8_t &flags, Callback finish) {
  const auto previous = flags;
  if (previous & 1u)
    return;
  flags = previous | 1u;
  register_exit_006c4a50(finish);
}

void free_tree_node(void *tree, void *node, volatile std::uint8_t &flags,
                    Callback finish);

void free_tree_children(void *tree, void *node, volatile std::uint8_t &flags,
                        Callback finish) {
  if (auto *left = field<void *>(node, 8))
    free_tree_node(tree, left, flags, finish);
  auto *right = field<void *>(node, 12);
  field<void *>(node, 8) = nullptr;
  if (right)
    free_tree_node(tree, right, flags, finish);
  field<void *>(node, 12) = nullptr;
}

// Server 0059CFE0 and 0059D070 read the right pointer after freeing the left.
void free_tree_node(void *tree, void *node, volatile std::uint8_t &flags,
                    Callback finish) {
  free_tree_children(tree, node, flags, finish);
  const auto previous = flags;
  if ((previous & 1u) == 0) {
    flags = previous | 1u;
    register_exit_006c4a50(finish);
    ensure_tree_pool(flags, finish);
  }
  ::_memFree(node);
  field<std::uint32_t>(tree, 0) = field<std::uint32_t>(tree, 0) - 1u;
}

void free_tree(void *tree, volatile std::uint8_t &flags, Callback finish) {
  if (auto *root = field<void *>(tree, 12)) {
    free_tree_children(tree, root, flags, finish);
    ensure_tree_pool(flags, finish);
    ensure_tree_pool(flags, finish);
    ::_memFree(root);
    const auto count = field<std::uint32_t>(tree, 0) - 1u;
    field<void *>(tree, 12) = nullptr;
    field<std::uint32_t>(tree, 0) = count;
  }
  field<void *>(tree, 12) = nullptr;
  field<std::uint32_t>(tree, 0) = 0;
}

} // namespace

// Server 00434780 uses its own model-state table.
__declspec(noinline) void __cdecl
activate_session_model_00434780(std::uint32_t index, std::uint8_t enabled) {
  auto *const state =
      field<std::uint8_t *>(game_zero_cell(0x0088f438), index * 4u);
  field<void *>(state, 0x40) = state + (enabled ? 0x28 : 0x10);
}

// Server 00433CB0. The selected-car constructor owns its own replacement path.
std::uint32_t __cdecl copy_session_model_00433cb0(std::uint32_t index,
                                                  void *descriptor,
                                                  void *auxiliary) {
  auto *const descriptor_bytes = static_cast<std::uint8_t *>(descriptor);
  const auto kind = background_word(descriptor_bytes).value;
  const auto flags = background_word(descriptor_bytes + 8).value;
  if (!prepare_session_model_type_00433610(kind))
    return 0;
  if (index == background_word(game_zero_cell(0x00c05996)).value)
    return copy_selected_session_model_00432d90(index, flags, kind, auxiliary);

  auto &object = field<void *>(game_zero_cell(0x00882570), index * 4);
  auto *const state_slot = game_zero_cell(0x0088f438 + index * 4);
  if (auto *const previous = object) {
    drop_model_reference(previous);
    object = nullptr;
    field<void *>(state_slot, 0) = nullptr;
  }
  auto *const created =
      create_session_model_00433d80(index, flags, kind, auxiliary, state_slot);
  object = created;
  if (!created)
    return 0;
  auto &references = field<std::uint32_t>(created, 0x3c);
  references = references + 1u;
  field<void *>(game_zero_cell(0x00c73e90), 0x9870 + index * 4) =
      created; // 00578970
  activate_session_model_00434780(index, 1);
  return 1;
}

// Server 00547840 / 00547850 / 005478A0 set up the 192-node pool.
void __cdecl cpp_initializer_00547840() {
  core::model_type_pool::initialize(game_zero_cell(0x00bee798));
  register_exit_006c4a50(finish_model_type_pool_005478b0);
}

// Server 005478C0 / 005478D0 bind the pool after initialization.
void __cdecl cpp_initializer_005478c0() {
  field<std::uint8_t *>(game_zero_cell(0x00bf2a44), 0) =
      game_zero_cell(0x00bee798);
}

// Server 004346F0 clears each of the 48 slots after its reference is released.
void __cdecl release_background_models_004346f0() {
  auto *slots = reinterpret_cast<void *volatile *>(game_zero_cell(0x00882570));
  for (unsigned i = 0; i != 48; ++i) {
    if (auto *model = slots[i]) {
      drop_model_reference(model);
      slots[i] = nullptr;
    }
  }
  release_selected_session_model_00432d30();
  clear_server_model_types_00434730();
}

// Server 0059B1E0. Release the secondary tree before reading the primary tree.
void __thiscall BackgroundStateReleaseView::release_contents_0059b1e0() {
  auto *bytes = reinterpret_cast<std::uint8_t *>(this);
  auto *const flags = game_zero_cell(0x00fa8c35);
  free_tree(bytes + 0x23, flags[0], second_service_pool_exit_0059cfc0);
  free_tree(bytes + 0x0f, flags[1], finish_primary_tree_0059cfd0);
}

namespace {

void release_background_state_service_0059b2f0() {
  auto &slot = *reinterpret_cast<BackgroundStateReleaseView *volatile *>(
      game_zero_cell(0x00dabf20));
  if (auto *service = slot) {
    service->release_contents_0059b1e0();
    ::_memFree(service);
    slot = nullptr;
  }
}

void close_voice(std::uint32_t state_address, std::uint32_t view_address,
                 unsigned active_byte) {
  auto *state = game_zero_cell(state_address);
  if (background_word(state + 0x380).value == 0)
    return;
  auto *view = reinterpret_cast<volatile std::uint8_t *>(
      background_word(game_zero_cell(view_address)).value);
  view[active_byte] = 0;
  core::background_detail::release_voice_state(state);
}

} // namespace

namespace {

// Server 005C29B0 / 005C2AC0 drain the real RTS receive ring.
void clear_context_received_005c2ac0(void *context) {
  auto *ring = static_cast<std::uint8_t *>(context) + 0x11f9;
  ::ringbufAdvanceTail(ring, ::ringbufUsed(ring));
}

// Server 00573E40 skips local rows even when the remote flag is set.
void clear_remote_client_views_00573e40() {
  auto *row = game_zero_cell(0x00c717a0);
  for (unsigned index = 0; index != 48; ++index, row += 0xce) {
    if (field<std::uint8_t>(row, 0) || !field<std::uint8_t>(row, 1))
      continue;
    field<std::uint8_t>(row, 1) = 0;
    field<std::uint8_t>(game_zero_cell(0x00c73e40), 0) = 1;
    remove_remote_recorded_model_005a9f30(index);
  }
}

} // namespace

// Server 00551310 reads the model index again after resetting the first packet.
__declspec(noinline) void __cdecl initialize_session_packets_00551310() {
  auto &pending = field<std::uint8_t>(game_zero_cell(0x00bf5e74), 0);
  if (in_background_005f8380() && pending) {
    using Method = void(__thiscall *)(void *);
    auto *background = background_interface_00bdfeb0;
    field<Method>(field<void *>(background, 0), 0x30)(background);
  }
  pending = 0;
  auto initialize = [](std::uint32_t base) {
    const auto index = background_word(game_zero_cell(0x00c05996)).value;
    auto *packet = game_zero_cell(base + index * 0x32cu);
    reset_model_aux_0059f5a0(packet);
    background_word(packet + 0x270).value = index;
  };
  initialize(0x00c07818);
  initialize(0x00b31e90);
}

// Server 005BAE00..005BAE49 (74 bytes), paired with Main 005BB2F0.
__declspec(noinline) void __cdecl deactivate_recording_session_005bae00() {
  set_game_background_request_0055a0c0(0);
  stop_recording_session_models_00550520();
  if (model_frame_enabled_00551390())
    initialize_session_packets_00551310();
  if (!recording_ready_00500310())
    return;

  set_recording_transition_00568820(active_model_transition_0055a120(), nullptr,
                                    0, 0, 0);
  change_recording_playback_00501fb0(20.0f, 0, 1);
}

void *__cdecl create_sound_sample_resource_004ece30(const char *, float,
                                                    std::uint8_t);

namespace {

using namespace core::background_detail;

SceneEffectTree &scene_effect_tree() {
  return *reinterpret_cast<SceneEffectTree *>(game_zero_cell(0x00e7a6e0));
}

void __cdecl finish_scene_effect_tree_005adba0() {
  clear_scene_effect_tree_at_exit(scene_effect_tree());
}

TrackSceneSound *__fastcall
delete_track_scene_sound_005ae2d0(TrackSceneSound *, void *, std::uint32_t);
const TrackSceneSoundMethods track_scene_sound_methods_006f61b4{
    delete_track_scene_sound_005ae2d0};

TrackSceneSound *__fastcall
delete_track_scene_sound_005ae2d0(TrackSceneSound *sound, void *,
                                  std::uint32_t flags) {
  return destroy_track_scene_sound<::_memFree>(
      sound, track_scene_sound_methods_006f61b4, flags);
}

// Server 005AE630 is a one-byte CRT exit callback.
void __cdecl finish_scene_effect_allocator_005ae630() {}

void release_scene_effect_tree_005add20() {
  auto &tree = scene_effect_tree();
  auto &guard = background_field<std::uint8_t>(game_zero_cell(0x00fa7dd5), 0);
  release_scene_effect_tree(tree, [&](menus::ResourceNodeBase *node) {
    guard_scene_effect_exit(guard, register_exit_006c4a50,
                            finish_scene_effect_allocator_005ae630);
    ::_memFree(node);
  });
}

} // namespace

// Server 005ADB50 initializes the sentinel before registering 005ADBA0.
void __cdecl cpp_initializer_005adb50() {
  core::background_detail::initialize_scene_effect_tree(scene_effect_tree());
  register_exit_006c4a50(finish_scene_effect_tree_005adba0);
}

// 005ADC00 receives a filename from the renderer's scene slot +0xC8.
void __cdecl register_track_scene_sound_005adc00(void *, void *,
                                                 const char *filename) {
  using namespace core::background_detail;
  register_track_scene_sound<
      compare_strings_006c6040,
      &SceneEffectTree::insert_track_scene_sound_005ae310,
      create_sound_sample_resource_004ece30>(
      scene_effect_tree(), track_scene_sound_methods_006f61b4, filename);
}

void __cdecl register_track_scene_sounds_005adbb0(void *scene) {
  core::background_detail::enumerate_track_scene_sounds(
      scene, register_track_scene_sound_005adc00);
}

// Server 005736D0. The three platform hooks return without changing state.
void __cdecl release_track_foreground_005736d0(void *, void *) {
  using namespace core::background_detail;
  reset_scene_driver_slots(game_zero_cell(0x00d76680),
                           game_zero_cell(0x00d7a7c0));
  release_track_models_00525380();
  release_scene_effect_tree_005add20();

  auto &scene = background_field<void *>(game_zero_cell(0x00c711d0), 0);
  release_track_sections_00598070(reinterpret_cast<std::int32_t>(scene));
  auto &attachment = background_field<void *>(game_zero_cell(0x00c711d4), 0);
  if (auto *const attached = attachment) {
    auto *const owner = scene;
    foreground_method<void(__thiscall *)(void *, void *)>(owner, 0x3c)(
        owner, attached);
    auto *const detached = attachment;
    foreground_method<void(__thiscall *)(void *)>(detached, 4)(detached);
    attachment = nullptr;
  }
  release_foreground_slot(
      background_field<void *>(game_zero_cell(0x00c711c8), 0));
  release_foreground_slot(
      background_field<void *>(game_zero_cell(0x00c711cc), 0));
  finish_track_render_state_005b53e0();
  release_scene_objects(game_zero_cell(0x00c7119c), ::_memFree);
  background_field<std::uint32_t>(game_zero_cell(0x00c5b2f0), 0) = 0;
  release_foreground_slot(scene);
  auto *const slots = game_zero_cell(0x00c70080);
  for (unsigned offset = 0; offset != 0x1040; offset += 0x104)
    release_foreground_slot(background_field<void *>(slots, offset));
  release_track_camera_00567910();
  release_track_paths_0050cb60();
  release_track_chassis_00550190();
  release_track_0050f2d0();
  configure_renderer_ec_005d2fb0(0, 1);
  clear_cars_0056c380();
}

// Server 0042B1A0 visits drivers in reverse index order and class views in
// forward order.
void __cdecl release_foreground_drivers_0042b1a0(void *, void *) {
  using namespace core::background_detail;
  auto &count = background_field<std::uint32_t>(game_zero_cell(0x00c73e78), 0);
  for (unsigned index = 48; index-- != 0;) {
    auto *const row = game_zero_cell(0x00c717a0) + index * 0xceu;
    if (background_field<void *>(row, 0xb6))
      remove_foreground_driver(
          row, index,
          background_field<std::uint8_t>(game_zero_cell(0x00da28b0), 0) != 0,
          game_zero_cell(0x00c71260), count);
  }
  for (unsigned index = 0; index != 5; ++index) {
    const auto series =
        background_field<std::int32_t>(game_zero_cell(0x00c5b350), 0);
    if (series >= background_field<std::int32_t>(game_zero_cell(0x00c5ba90), 0))
      continue;
    const auto flags = background_field<std::uint32_t>(
        game_zero_cell(0x00c5b438 + static_cast<std::uint32_t>(series) * 108u),
        0);
    if (flags & (1u << index))
      release_class_view(game_zero_cell(0x00871768) + index * 0xe00u,
                         game_zero_cell(0x00c711d0));
  }
  release_class_resources(game_zero_cell(0x00871730),
                          game_zero_cell(0x008716f8),
                          game_zero_cell(0x00875d7c));
}

// Server 005737E0. The 00578090 hook jumps to a bare return.
void __cdecl release_session_runtime_005737e0() {
  clear_replay_ambient_00592f80();
  flush_replay_effects_005ae0e0();
  request_foreground_action_005f74b0(release_track_foreground_005736d0, nullptr,
                                     nullptr);
  request_foreground_action_005f74b0(release_foreground_drivers_0042b1a0,
                                     nullptr, nullptr);
  prune_registered_audio_voices_004ee730();
  request_foreground_action_005f74b0(release_model_sound_banks_00412020,
                                     nullptr, nullptr);
}

// Server 0055A3E0.
__declspec(noinline) void __cdecl release_leaving_session_0055a3e0() {
  reset_background_interfaces_00538bf0();
  release_session_transition_00568740(game_zero_cell(0x00c05a47));
  if (recording_active_00500f90())
    stop_recording_00501640();
  if (recording_playing_00501f70())
    set_recording_mode_00502660(1);
  shutdown_recording_00500240();
  clear_remote_client_views_00573e40();
}

// Server 0055A420.
void __cdecl leave_background_session_0055a420() {
  release_leaving_session_0055a3e0();
  set_game_background_phase_0055a000(3);

  while (field<std::uint8_t>(game_zero_cell(0x00da28b0), 0)) {
    clear_context_received_005c2ac0(background_context());
    background_sleep_005f7aa0();
  }
  auto &active = field<std::uint8_t>(game_zero_cell(0x00c07212), 0);
  if (active) {
    release_session_runtime_005737e0();
    active = 0;
  }
  clear_context_received_005c2ac0(background_context());
  auto *modes =
      static_cast<volatile std::uint8_t *>(game_zero_cell(0x00c07208));
  modes[2] = 0;
  modes[3] = 0;
  modes[0] = 0;
  modes[1] = 0;
}

// Server 00578140 uses its own link and payload pools.
void __fastcall end_model_bank_session_00578140(void *bank) {
  core::session_bank_detail::end_session(static_cast<std::uint8_t *>(bank),
                                         game_zero_cell(0x00c73e90));
}

// Server 00566C50..00566D6B. The two native platform hooks return immediately.
void __cdecl finalize_background_race_00566c50() {
  auto &request = background_word(game_zero_cell(0x00c05844)).value;
  if (game_background_phase_0055a0b0() == 4 &&
      (request == 1u || request == 2u)) {
    background_word(game_zero_cell(0x00c05a47)).value = 0x3f800000u;
    request = 0;
  }
  field<std::uint8_t>(game_zero_cell(0x00bd01a0), 0x64) = 0;
  finalize_background_interfaces_00538d40();
  if (recording_active_00500f90())
    stop_recording_00501640();
  if (recording_playing_00501f70())
    set_recording_mode_00502660(1);
  if (recording_ready_00500310() &&
      field<std::uint8_t>(game_zero_cell(0x00c52540), 0))
    reset_recording_00500fb0();

  auto *row = game_zero_cell(0x00c110a0);
  for (unsigned index = 0; index != 48; ++index, row += 0x15b8) {
    if (field<std::uint8_t>(row, 0x59a) && background_word(row + 4).value)
      unlink_client_model_00563240(row);
  }
  if (context_mode_005c2830(background_context()) != 1)
    end_model_bank_session_00578140(game_zero_cell(0x00c73e90));
  if (request == 3u) {
    request = 0;
    stop_recording_session_models_00550520();
    if (recording_ready_00500310()) {
      set_recording_transition_00568820(game_zero_cell(0x00c05a47), nullptr, 0,
                                        0, 0.0f);
      change_recording_playback_00501fb0(20.0f, 0, 1);
    }
  }
  initialize_session_packets_00551310();
  background_word(game_zero_cell(0x00c05850)).value = 0;
}

void __cdecl update_client_transfer_005b57c0(void *);

// Server 0055A330 returns the active-session byte in AL.
std::uint8_t __cdecl background_session_active_0055a330() {
  return *static_cast<const volatile std::uint8_t *>(
      game_zero_cell(0x00c07212));
}

// Server 0055A9F0..0055AA88. Transfer callbacks can change the context at
// 00C07204.
void __cdecl finish_background_disconnect_0055a9f0() {
  const auto state = context_state_005c2850(background_context());
  if (state != 0) {
    if (state >= 1 && state <= 4) {
      update_client_transfer_005b57c0(background_context());
      close_primary_context_005c2420(background_context());
    }
    return;
  }

  if (background_session_active_0055a330())
    leave_background_session_0055a420();
  if (context_mode_005c2830(background_context()) != 1)
    release_background_models_004346f0();
  set_game_background_index_0055a640(-1);
  set_game_background_phase_0055a000(0);
  release_client_transport_005c3060(
      context_socket_005c2940(background_context()));
  release_primary_context_005c23d0(background_context());
  *reinterpret_cast<void *volatile *>(game_zero_cell(0x00c07204)) = nullptr;
}

// Server 0055CF40..0055D031. Reload the context after each call that may change
// it.
void __cdecl close_game_background_0055cf40() {
  if (primary_voice_connected_005b0050())
    close_primary_voice_005b0070();
  if (*static_cast<const volatile std::uint8_t *>(game_zero_cell(0x00c0721b)))
    close_voice(0x00eaa2b0, 0x00eabfd3, 4);
  *static_cast<volatile std::uint8_t *>(game_zero_cell(0x00d3a094)) = 0;

  if (auto *context = background_context()) {
    close_primary_context_005c2420(context);
    while (context_state_005c2850(background_context()))
      background_sleep_005f7aa0();
    if (*static_cast<const volatile std::uint8_t *>(
            game_zero_cell(0x00c07212))) {
      if (game_background_phase_0055a0b0() == 4)
        finalize_background_race_00566c50();
      leave_background_session_0055a420();
    }
    if (context_mode_005c2830(background_context()) != 1)
      release_background_models_004346f0();
    release_client_transport_005c3060(
        context_socket_005c2940(background_context()));
    release_primary_context_005c23d0(background_context());
    *reinterpret_cast<void *volatile *>(game_zero_cell(0x00c07204)) = nullptr;
  }

  while (server_running_005f77b0())
    background_sleep_005f7aa0();
  release_background_state_service_0059b2f0();
  *static_cast<volatile std::uint8_t *>(game_zero_cell(0x00f5b9ba)) = 0;
  end_network_contexts_005c20e0();
  end_game_task_updates_0056f5e0();
}

#pragma runtime_checks("", off)
// Same frame-free RTS import forwarder as Main 005CFCE4 in rts_bindings.cpp.
#pragma optimize("gty", on)
extern "C" std::int32_t __cdecl server_bgcar_alloc_005cf7f4(
    void **memory, std::uint32_t bytes) {
  return static_cast<int>(::_memAlloc(memory, bytes));
}
#pragma optimize("", on)

namespace {
// Server 0059B1A0..0059B1DD. Leave both trailing snapshot words untouched.
core::BackgroundStateServicePrefix *initialize_0059b1a0(void *memory) {
  auto *const base = static_cast<std::uint8_t *>(memory);
  base[0] = 0;
  base[1] = 0;
  base[2] = 0;
  std::memset(base + 0x03, 0, 0x34);
  auto *const first_list = base + 0x13;
  auto *const second_list = base + 0x27;
  std::memcpy(base + 0x17, &first_list, sizeof(first_list));
  std::memcpy(base + 0x2b, &second_list, sizeof(second_list));
  return reinterpret_cast<core::BackgroundStateServicePrefix *>(memory);
}
} // namespace

// Server 0059B2B0..0059B2E9.
core::BackgroundStateServicePrefix *__cdecl
acquire_background_state_service_0059b2b0() {
  auto &slot = *reinterpret_cast<core::BackgroundStateServicePrefix *volatile *>(
      server_zero_state_00760000 + 0x64bf20u);
  if (slot != nullptr)
    return slot;
  void *memory = nullptr;
  if (server_bgcar_alloc_005cf7f4(&memory, 0x3fu) && memory != nullptr) {
    slot = initialize_0059b1a0(memory);
    return slot;
  }
  slot = nullptr;
  return nullptr;
}
#pragma runtime_checks("", restore)

// Server 0059B160 acquires again after the context checks; 0059B530 dispatches
// phase 5.
void __cdecl update_game_states_0059b160() {
  if (!acquire_background_state_service_0059b2b0())
    return;
  if (!is_socket_context_005c2800(background_context()) ||
      context_mode_005c2830(background_context()) != 1)
    return;
  auto *const service = acquire_background_state_service_0059b2b0();
  if (game_background_phase_0055a0b0() == 5)
    update_background_state_phase_five_0059b340(service);
}

// Server 0055CA00..0055CB64. Context and interface slots can change after a
// call.
void __cdecl task_callback_0055ca00() {
  ::testStackUsageBegin(game_background_begin_text_0074cf20, 0x3c00ul);
  initialize_game_background_0055cbf0();
  background_sleep_005f7aa0();
  game_background_bind_queue_0074cb60(0, game_zero_cell(0x00c0585c));
  while (server_running_005f77b0()) {
    if (!foreground_running_005f7790() || game_background_phase_0055a0b0() == 7)
      break;
    if (core::game_control_word_005676f0() != 0x77f)
      core::reset_game_control_word_00567704(1, 3);
    set_game_wake_0055a130(expected_task_wake_005f7b00());
    drain_task_updates_005f89d0();
    if (clock_smash_pending_005f7730()) {
      reset_game_background_clock_0055cb70();
      clear_clock_smash_005f7750();
    }
    if (!is_socket_context_005c2800(background_context()) ||
        context_mode_005c2830(background_context()) != 1 ||
        context_state_005c2850(background_context()) != 2) {
      update_game_session_0057a6d0();
    }
    if (!is_socket_context_005c2800(background_context()) ||
        context_mode_005c2830(background_context()) != 1)
      update_game_background_0055c340();
    update_game_background_views_00573f00();
    update_background_records_0053a680(records_interface_00bdfea8);
    publish_background_records_0053a8e0(records_interface_00bdfea8);
    update_background_second_object_0053bf50(startup_slot_00bdfeac);
    publish_game_background_0055cea0();
    update_game_states_0059b160();
    background_sleep_005f7aa0();
  }
  close_game_background_0055cf40();
  set_game_background_index_0055a640(-1);
  set_game_background_phase_0055a000(0);
  ::testStackUsageEnd(game_background_end_text_0074cf24, 0x3c00ul);
}

using VersionText = const char *(__cdecl *)();
extern "C" VersionText server_product_version_006e8670;
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:_server_product_version_006e8670=__imp_?productVersionString@@YAPBDXZ")

using WindowAddress = void *(__cdecl *)();
extern "C" WindowAddress server_window_address_006e8544;
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:_server_window_address_006e8544=__imp_?rtsGetHandle@@YAPAXXZ")

// Server 005D2EA0.
std::int32_t __cdecl desktop_depth_005d2ea0() {
  auto window = *static_cast<HWND *>(server_window_address_006e8544());
  if (!window)
    window = GetActiveWindow();
  if (!window)
    return 16;
  const auto dc = GetDC(window);
  const auto depth = GetDeviceCaps(dc, BITSPIXEL);
  ReleaseDC(window, dc);
  return depth;
}

// Server 0057D840 and 0057D850 have no state.
std::int32_t __cdecl begin_0057d840() { return 1; }
void __cdecl end_0057d850() {}

std::uint32_t __cdecl mode_0056ddc0() {
  return !static_cast<volatile std::uint8_t &>(dedicated_mode_veto_00c5e489) &&
         (static_cast<volatile std::uint8_t &>(
              dedicated_mode_override_00c5e495) ||
          static_cast<volatile std::uint8_t &>(
              dedicated_mode_default_00c5c3ee));
}

void __cdecl set_dedicated_mode_0056ddf0(std::uint8_t value) {
  static_cast<volatile std::uint8_t &>(dedicated_mode_override_00c5e495) =
      value;
}

extern const double game_expiration_threshold_006e94b0 = 0.0;

namespace {

char game_text_0072b4f8[] = "main";
char game_text_0072b500[] = "core.ini";
char game_text_0072b50c[] = "-freezeanims";
char game_text_0072b51c[] = "app.ini";
char game_text_0072b524[] = "-nointro";
char game_text_0072b530[] = "intro.bik";
char game_text_0072b53c[] = "NR2003";
char game_text_0072b544[] = "NR2003";
char game_text_0072b54c[] = "rendserv.dll";
char game_text_0072b55c[] = "app.ini";
char game_text_0072b564[] = "core.ini";
char game_text_0072b570[] = "config.exe \"";
char game_text_0072b57e[] = "\"";
char game_text_0072b580[] = "config.exe";
char game_text_0072b58c[] = "main";

template <std::size_t N>
bool matches_flag(const char *argument, const char (&flag)[N]) {
  for (std::size_t i = 0; i < N; ++i) {
    if (argument[i] != flag[i])
      return false;
  }
  return true;
}

bool game_expired() {
  using ExpirationFn = double(__cdecl *)();
  return reinterpret_cast<ExpirationFn>(&secondsPastExpiration)() >
         game_expiration_threshold_006e94b0;
}

} // namespace

// Server 0043E5A0..0043E97E.
std::uint32_t __cdecl game_main_0043e5a0(std::int32_t count, char **arguments) {
  auto &argv = static_cast<char **volatile &>(game_arguments_00893d54);
  auto &argc =
      static_cast<volatile std::int32_t &>(game_argument_count_00893d58);
  auto &configuration =
      static_cast<volatile GameConfiguration &>(game_configuration_0072b310);
  argv = arguments;
  argc = count;
  if (game_expired())
    return 0xbeeff00d;

  ::testStackUsageBegin(game_text_0072b4f8, 0x7c00);
  task_begin_005f7b10();
  std::uint32_t seed;
  do {
    seed = static_cast<std::uint32_t>(::rdtsc());
  } while (seed == 0);
  core::seed_server_random_005f5160(static_cast<std::int32_t>(seed), 0);

  bool ran = false;
  if (static_cast<int>(::libfileBegin())) {
    bool freeze = false;
    if (static_cast<int>(::fileChDir(::fileGetHomeDir()))) {
      ::ProfileManager::Load(0, game_text_0072b500);
      set_dedicated_mode_0056ddf0(1);
      if (mode_0056ddc0()) {
        if (value_00500300() == 0)
          set_value_005002e0(0x200);
        freeze = true;
      }
      if (count > 1) {
        auto *const values = argv;
        for (std::int32_t i = 0; i < count; ++i) {
          if (matches_flag(values[i], game_text_0072b50c)) {
            freeze = true;
            break;
          }
        }
      }
      ::ProfileManager::Load(10, game_text_0072b51c);
    }

    const auto adapter = configuration.adapter;
    bool use_display = false;
    if (adapter >= 0) {
      const auto depth = desktop_depth_005d2ea0();
      use_display = configuration.desktop_depth == depth;
    }
    if (use_display) {
      bool skip_intro = count > 1 && matches_flag(argv[1], game_text_0072b524);
      if (mode_0056ddc0() || !value_00443070())
        skip_intro = true;
      const auto height = configuration.height;
      const auto width = configuration.width;
      const auto option = configuration.window_option != 0;
      const auto y = static_cast<volatile std::int32_t &>(window_y_00893d98);
      const auto x = static_cast<volatile std::int32_t &>(window_x_00893d94);
      const auto *product = ::productName();
      const auto *version = server_product_version_006e8670();
      const auto *confidentiality = ::confidentialityMessage();
      begin_window_004e7f60(confidentiality, version, product,
                            skip_intro ? nullptr : game_text_0072b530, option,
                            x, y, width, height);
      begin_005cff00(1);
      if (begin_00556850()) {
        if (begin_0057d840()) {
          if (static_cast<std::uint8_t>(value_0055d050()))
            begin_005c8240(game_text_0072b53c);
          begin_0061c850(game_text_0072b544, ::fileGetHomeDir());
          begin_0041c0e0();
          begin_00415220();
          begin_00581220();
          begin_004697f0();
          begin_0060ddc0(window_input_option_00893d90 != 0, 0x66, 0x67, 0x65);
          char renderer[256]{renderer_initial_byte_00893d9c};
          renderer_filename_004415e0(renderer, sizeof(renderer));
          if (bind_renderer_005d2c90(renderer)) {
            const bool freeze_task =
                compare_strings_006c6040(renderer, game_text_0072b54c) == 0 ||
                freeze;
            if (!value_00443090() || freeze_task)
              task_flag_00f7196c = 1;
            task_start_005f8070(task_callback_0057db80, task_callback_0055ca00,
                                task_callback_00546a90, 0x24, false);
            unbind_renderer_005d2f50();
          }
          end_0060df00();
          end_004699b0();
          end_004152e0();
          end_0041c100();
          end_005c8280();
          end_0057d850();
          ran = true;
        }
        end_005568a0();
      }
      end_005cff20();
      if (static_cast<int>(::fileChDir(::fileGetHomeDir()))) {
        ::ProfileManager::Save(10, game_text_0072b55c);
        ::ProfileManager::Save(0, game_text_0072b564);
      }
    } else if (argc >= 1) {
      char command[256];
      auto *end = command;
      for (auto *src = game_text_0072b570; *src; ++src)
        *end++ = *src;
      const auto *slash =
          core::find_last_character_006c5b20(argv[0], '\\'); // Server 006C5630.
      const auto *name = slash ? slash + 1 : argv[0];
      while (*name)
        *end++ = *name++;
      *end++ = game_text_0072b57e[0];
      *end = game_text_0072b57e[1];
      request_launch_005f4c30(game_text_0072b580, command, 0);
      ran = true;
    }
    ::libfileEnd();
  }
  task_end_005f8000();
  ::testStackUsageEnd(game_text_0072b58c, 0x7c00);
  return ran ? 0 : 1;
}

std::uint32_t __cdecl game_main_005f5110(std::int32_t count, char **arguments) {
  return game_main_0043e5a0(count, arguments);
}

void *__cdecl create_sound_sample_from_file_004ece80(::PapyFile *, float,
                                                     std::int32_t, std::int32_t);

namespace {

// server.exe 006F901C: WaveResource vtable (valid, read, deleting dtor, ready).
struct ServerWaveResource {
  void *const *table;
  std::uint32_t references;
  std::uint32_t type;
  void *sample;
};
static_assert(sizeof(ServerWaveResource) == 0x10);

bool __fastcall server_wave_resource_valid_00612770(ServerWaveResource *self, void *) {
  return self->sample != nullptr;
}

bool __fastcall server_wave_resource_read_006197a0(ServerWaveResource *self, void *,
                                                   ::PapyFile *file) {
  if (!file)
    return false;
  self->sample = create_sound_sample_from_file_004ece80(file, 1.0f, 0, -1);
  return self->sample != nullptr;
}

ServerWaveResource *__fastcall server_wave_resource_destroy_00612780(
    ServerWaveResource *self, void *, std::uint32_t flags) {
  if (self->sample) {
    auto **vtable = *reinterpret_cast<void ***>(self->sample);
    reinterpret_cast<void(__thiscall *)(void *, std::uint32_t)>(vtable[0])(
        self->sample, 1u);
    self->sample = nullptr;
  }
  if (flags & 1u)
    ::_memFree(self);
  return self;
}

bool __fastcall server_wave_resource_ready_005fc280(ServerWaveResource *, void *) {
  return true;
}

void *const server_wave_resource_table_006f901c[4] = {
    reinterpret_cast<void *>(&server_wave_resource_valid_00612770),
    reinterpret_cast<void *>(&server_wave_resource_read_006197a0),
    reinterpret_cast<void *>(&server_wave_resource_destroy_00612780),
    reinterpret_cast<void *>(&server_wave_resource_ready_005fc280),
};

// server.exe 0089D4E4: SessionVoiceControl storage (primary 413 records at 0089D4F0,
// secondary 132 records at 008A0EC8, stride 0x21).
core::SessionVoiceRecord *server_voice_primary() {
  return reinterpret_cast<core::SessionVoiceRecord *>(
      server_zero_state_00760000 + (0x0089d4f0u - 0x00760000u));
}

core::SessionVoiceRecord *server_voice_secondary() {
  return reinterpret_cast<core::SessionVoiceRecord *>(
      server_zero_state_00760000 + (0x008a0ec8u - 0x00760000u));
}

menus::ResourceManager *server_resource_manager() {
  return *reinterpret_cast<menus::ResourceManager *const volatile *>(
      server_zero_state_00760000 + (0x00f719a0u - 0x00760000u));
}

void server_tree_unlink(menus::ResourceTree &tree, menus::ResourceNodeBase *node) {
  auto *const parent = node->parent;
  menus::ResourceNodeBase *replacement = nullptr;
  if (!node->left) {
    replacement = node->right;
  } else if (!node->right) {
    replacement = node->left;
  } else {
    auto *succ = node->right;
    while (succ->left)
      succ = succ->left;
    if (succ->parent != node) {
      succ->parent->left = succ->right;
      if (succ->right)
        succ->right->parent = succ->parent;
      succ->right = node->right;
      succ->right->parent = succ;
    }
    succ->left = node->left;
    succ->left->parent = succ;
    replacement = succ;
  }
  if (replacement)
    replacement->parent = parent;
  if (parent == &tree.sentinel || parent->left == node)
    parent->left = replacement;
  else
    parent->right = replacement;
  if (tree.count > 0)
    --tree.count;
}

// server.exe 00612460: release a resource from Server's ResourceManager without pulling Main objects.
void server_resource_release_00612460(menus::ResourceManager *mgr, void *object) {
  if (!mgr || !object)
    return;
  auto *const resource = static_cast<menus::Resource *>(object);
  menus::ResourceNodeBase *found = nullptr;
  for (auto *node = mgr->by_pointer.sentinel.left; node != nullptr;) {
    const auto key_ptr = reinterpret_cast<std::uintptr_t>(
        reinterpret_cast<menus::ResourceNode *>(node)->key.resource);
    const auto target_ptr = reinterpret_cast<std::uintptr_t>(resource);
    if (key_ptr < target_ptr) {
      node = node->right;
    } else if (target_ptr < key_ptr) {
      node = node->left;
    } else {
      found = node;
      break;
    }
  }
  if (!found)
    return;
  if (resource->references > 1u) {
    --resource->references;
    return;
  }
  resource->references = 0;
  auto *const ptr_node = reinterpret_cast<menus::ResourceNode *>(found);
  const char *const name = ptr_node->key.name;
  server_tree_unlink(mgr->by_pointer, found);
  if (name) {
    for (auto *node = mgr->by_name.sentinel.left; node != nullptr;) {
      const int cmp = std::strcmp(
          reinterpret_cast<menus::ResourceNode *>(node)->key.name, name);
      if (cmp < 0) {
        node = node->right;
      } else if (cmp > 0) {
        node = node->left;
      } else {
        auto *const name_node = reinterpret_cast<menus::ResourceNode *>(node);
        server_tree_unlink(mgr->by_name, node);
        if (name_node->key.name)
          ::_memFree(name_node->key.name);
        ::_memFree(name_node);
        break;
      }
    }
    ::_memFree(ptr_node->key.name);
  }
  ::_memFree(ptr_node);
  using Destroy = void(__thiscall *)(menus::Resource *, std::uint32_t);
  reinterpret_cast<Destroy>(resource->table[2])(resource, 1u);
}

// server.exe 00611C70 (WAV path): load or addref a WAV resource in Server's ResourceManager.
void *server_resource_load_wave_00611c70(menus::ResourceManager *mgr,
                                         const char *directory,
                                         const char *name) {
  if (!mgr || !directory || !directory[0] || !name || !name[0])
    return nullptr;
  char path[256]{};
  std::strncat(path, directory, sizeof(path) - 1u);
  std::strncat(path, "/", sizeof(path) - std::strlen(path) - 1u);
  std::strncat(path, name, sizeof(path) - std::strlen(path) - 1u);
  for (std::size_t i = 0; path[i] != '\0'; ++i) {
    if (path[i] >= 'A' && path[i] <= 'Z')
      path[i] = static_cast<char>(path[i] - 'A' + 'a');
  }

  // Lookup in by_name tree.
  menus::ResourceNodeBase *parent = &mgr->by_name.sentinel;
  bool go_left = true;
  for (auto *node = mgr->by_name.sentinel.left; node != nullptr;) {
    parent = node;
    const int cmp = std::strcmp(
        path, reinterpret_cast<menus::ResourceNode *>(node)->key.name);
    if (cmp == 0) {
      auto *const existing =
          reinterpret_cast<menus::ResourceNode *>(node)->key.resource;
      ++existing->references;
      return existing;
    }
    go_left = (cmp < 0);
    node = go_left ? node->left : node->right;
  }

  if (static_cast<int>(::fileChDir(::fileGetHomeDir())) == 0 ||
      static_cast<int>(::fileChDir(directory)) == 0)
    return nullptr;
  ::PapyFile *file = nullptr;
  if (static_cast<int>(::libfileOpenRead(&file, name)) == 0)
    return nullptr;

  void *res_mem = nullptr;
  ServerWaveResource *resource = nullptr;
  bool ok = false;
  if (::_memAlloc(&res_mem, sizeof(ServerWaveResource)) != 0 && res_mem) {
    resource = static_cast<ServerWaveResource *>(res_mem);
    resource->table = server_wave_resource_table_006f901c;
    resource->references = 1;
    resource->type = 3;
    resource->sample = nullptr;
    ok = server_wave_resource_read_006197a0(resource, nullptr, file);
  }
  ::fileClose(file);
  if (!resource)
    return nullptr;
  if (!ok) {
    server_wave_resource_destroy_00612780(resource, nullptr, 1u);
    return nullptr;
  }

  const auto path_len = static_cast<std::uint32_t>(std::strlen(path)) + 1u;
  void *name_node_mem = nullptr;
  void *ptr_node_mem = nullptr;
  void *name_copy_a = nullptr;
  void *name_copy_b = nullptr;
  if (::_memAlloc(&name_node_mem, sizeof(menus::ResourceNode)) && name_node_mem &&
      ::_memAlloc(&ptr_node_mem, sizeof(menus::ResourceNode)) && ptr_node_mem &&
      ::_memAlloc(&name_copy_a, path_len) && name_copy_a &&
      ::_memAlloc(&name_copy_b, path_len) && name_copy_b) {
    std::memcpy(name_copy_a, path, path_len);
    std::memcpy(name_copy_b, path, path_len);

    auto *const name_node = static_cast<menus::ResourceNode *>(name_node_mem);
    std::memset(name_node, 0, sizeof(*name_node));
    name_node->base.parent = parent;
    name_node->key.name = static_cast<char *>(name_copy_a);
    name_node->key.resource = reinterpret_cast<menus::Resource *>(resource);
    if (parent == &mgr->by_name.sentinel || go_left)
      parent->left = &name_node->base;
    else
      parent->right = &name_node->base;
    ++mgr->by_name.count;

    auto *ptr_parent = &mgr->by_pointer.sentinel;
    bool ptr_left = true;
    for (auto *node = mgr->by_pointer.sentinel.left; node != nullptr;) {
      ptr_parent = node;
      ptr_left = (reinterpret_cast<std::uintptr_t>(resource) <
                  reinterpret_cast<std::uintptr_t>(
                      reinterpret_cast<menus::ResourceNode *>(node)->key.resource));
      node = ptr_left ? node->left : node->right;
    }
    auto *const ptr_node = static_cast<menus::ResourceNode *>(ptr_node_mem);
    std::memset(ptr_node, 0, sizeof(*ptr_node));
    ptr_node->base.parent = ptr_parent;
    ptr_node->key.name = static_cast<char *>(name_copy_b);
    ptr_node->key.resource = reinterpret_cast<menus::Resource *>(resource);
    if (ptr_parent == &mgr->by_pointer.sentinel || ptr_left)
      ptr_parent->left = &ptr_node->base;
    else
      ptr_parent->right = &ptr_node->base;
    ++mgr->by_pointer.count;
  } else {
    if (name_node_mem) ::_memFree(name_node_mem);
    if (ptr_node_mem) ::_memFree(ptr_node_mem);
    if (name_copy_a) ::_memFree(name_copy_a);
    if (name_copy_b) ::_memFree(name_copy_b);
  }
  return resource;
}

void clear_server_voice_primary_states() {
  auto *const records = server_voice_primary();
  for (std::uint32_t i = 0; i != 413; ++i)
    records[i].state = 0;
}

void release_server_voice_records(core::SessionVoiceRecord *records,
                                  std::uint32_t count) {
  for (std::uint32_t i = 0; i != count; ++i) {
    if (void *const resource = records[i].resource)
      server_resource_release_00612460(server_resource_manager(), resource);
    records[i].resource = nullptr;
    records[i].state = 0;
  }
}

void clear_voice_resource_flag(void *resource) {
  auto *const flags =
      reinterpret_cast<std::uint32_t *>(static_cast<std::uint8_t *>(resource) + 0x10);
  *flags &= ~1u;
}

// server.exe 0072D394 / 00731AB8 / 00732148: Server-local spotter voice definition tables
// (internal linkage so Main's session_voice_load.obj is not pulled in).
core::SessionVoiceDefinitionStorage session_voice_definitions_0072e394 = {
#include "session_voice_definitions.inc"
};

const char *const server_voice_extra_names_00731ab8[10] = {
    "RADON1.WAV", "RADON2.WAV", "RADON3.WAV", "RADON4.WAV", "NOISE1.WAV",
    "NOISE2.WAV", "RADOFF1.WAV", "RADOFF2.WAV", "RADOFF3.WAV", "RADOFF4.WAV",
};

const char *const server_voice_secondary_names_00732148[132] = {
    "THE.WAV", "THEOHCAR.WAV", "THEDBLOHCAR.WAV", "THETRPLOHCAR.WAV",
    "THEOH.WAV", "THEDBLOH.WAV", "THE1.WAV", "THE2.WAV", "THE3.WAV",
    "THE4.WAV", "THE5.WAV", "THE6.WAV", "THE7.WAV", "THE8.WAV", "THE9.WAV",
    "01CAR.WAV", "02CAR.WAV", "03CAR.WAV", "04CAR.WAV", "05CAR.WAV",
    "06CAR.WAV", "07CAR.WAV", "08CAR.WAV", "09CAR.WAV", "1CAR.WAV",
    "2CAR.WAV", "3CAR.WAV", "4CAR.WAV", "5CAR.WAV", "6CAR.WAV", "7CAR.WAV",
    "8CAR.WAV", "9CAR.WAV", "10CAR.WAV", "11CAR.WAV", "12CAR.WAV", "13CAR.WAV",
    "14CAR.WAV", "15CAR.WAV", "16CAR.WAV", "17CAR.WAV", "18CAR.WAV", "19CAR.WAV",
    "20CAR.WAV", "21CAR.WAV", "22CAR.WAV", "23CAR.WAV", "24CAR.WAV", "25CAR.WAV",
    "26CAR.WAV", "27CAR.WAV", "28CAR.WAV", "29CAR.WAV", "30CAR.WAV", "31CAR.WAV",
    "32CAR.WAV", "33CAR.WAV", "34CAR.WAV", "35CAR.WAV", "36CAR.WAV", "37CAR.WAV",
    "38CAR.WAV", "39CAR.WAV", "40CAR.WAV", "41CAR.WAV", "42CAR.WAV", "43CAR.WAV",
    "44CAR.WAV", "45CAR.WAV", "46CAR.WAV", "47CAR.WAV", "48CAR.WAV", "49CAR.WAV",
    "50CAR.WAV", "51CAR.WAV", "52CAR.WAV", "53CAR.WAV", "54CAR.WAV", "55CAR.WAV",
    "56CAR.WAV", "57CAR.WAV", "58CAR.WAV", "59CAR.WAV", "60CAR.WAV", "61CAR.WAV",
    "62CAR.WAV", "63CAR.WAV", "64CAR.WAV", "65CAR.WAV", "66CAR.WAV", "67CAR.WAV",
    "68CAR.WAV", "69CAR.WAV", "70CAR.WAV", "71CAR.WAV", "72CAR.WAV", "73CAR.WAV",
    "74CAR.WAV", "75CAR.WAV", "76CAR.WAV", "77CAR.WAV", "78CAR.WAV", "79CAR.WAV",
    "80CAR.WAV", "81CAR.WAV", "82CAR.WAV", "83CAR.WAV", "84CAR.WAV", "85CAR.WAV",
    "86CAR.WAV", "87CAR.WAV", "88CAR.WAV", "89CAR.WAV", "90CAR.WAV", "91CAR.WAV",
    "92CAR.WAV", "93CAR.WAV", "94CAR.WAV", "95CAR.WAV", "96CAR.WAV", "97CAR.WAV",
    "98CAR.WAV", "99CAR.WAV", "THE100CAR.WAV", "THE200CAR.WAV", "THE300CAR.WAV",
    "THE400CAR.WAV", "THE500CAR.WAV", "THE600CAR.WAV", "THE700CAR.WAV",
    "THE800CAR.WAV", "THE900CAR.WAV",
};

// server.exe 004534B0.
const char *server_voice_name_004534b0(std::int32_t index) {
  if (index >= 0 && index < 403)
    return session_voice_definitions_0072e394.rows[index].filename;
  if (index >= 403 && index < 413)
    return server_voice_extra_names_00731ab8[index - 403];
  return "NOISE1.WAV";
}

// server.exe 004534F0.
std::uint32_t server_voice_state_004534f0(std::int32_t index) {
  return (index >= 0 && index < 403)
             ? session_voice_definitions_0072e394.rows[index].message_id
             : 0u;
}

// server.exe 004ED280 (header probe): read WAV format metadata (rate, bits, channels) from PapyFile.
void probe_server_wave_header_004ed280(::PapyFile *file, std::uint32_t *out_rate,
                                       std::uint16_t *out_bits,
                                       std::uint16_t *out_channels) {
  const auto size = static_cast<std::int32_t>(::fileSize(file));
  std::int32_t length = size < 0x800 ? size : 0x800;
  for (int attempt = 0; attempt < 5 && length > 0 && length <= size; ++attempt) {
    void *buf = nullptr;
    if (!::_memAlloc(&buf, static_cast<std::uint32_t>(length)) || !buf)
      return;
    ::fileSeekFromStart(file, 0);
    bool parsed = false;
    if (static_cast<std::uint32_t>(
            ::_fileReadExact(file, buf, static_cast<std::uint32_t>(length))) != 0) {
      MMIOINFO info{};
      info.pchBuffer = static_cast<HPSTR>(buf);
      info.cchBuffer = length;
      info.fccIOProc = FOURCC_MEM;
      if (HMMIO handle = ::mmioOpenA(nullptr, &info, 0)) {
        MMCKINFO riff{};
        riff.fccType = mmioFOURCC('W', 'A', 'V', 'E');
        if (::mmioDescend(handle, &riff, nullptr, MMIO_FINDRIFF) == 0) {
          MMCKINFO fmt{};
          fmt.ckid = mmioFOURCC('f', 'm', 't', ' ');
          if (::mmioDescend(handle, &fmt, &riff, MMIO_FINDCHUNK) == 0) {
            WAVEFORMATEX wf{};
            const auto to_read =
                fmt.cksize < sizeof(wf) ? static_cast<LONG>(fmt.cksize)
                                        : static_cast<LONG>(sizeof(wf));
            if (::mmioRead(handle, reinterpret_cast<HPSTR>(&wf), to_read) >= 16) {
              *out_rate = wf.nSamplesPerSec;
              *out_bits = wf.wBitsPerSample;
              *out_channels = wf.nChannels;
              parsed = true;
            }
          }
        }
        ::mmioClose(handle, 0);
      }
    }
    ::_memFree(buf);
    if (parsed)
      return;
    length *= 2;
  }
}

// server.exe 00453510: refresh/probe a single spotter voice record in dispatch mode.
void refresh_server_session_voice_00453510(core::SessionVoiceRecord *record) {
  void *const source = sound_dispatch_source_00731a3c;
  const char *const name = record->name;
  if (!source || !name)
    return;
  auto **table = *reinterpret_cast<void ***>(source);
  if (record->load_required == 0) {
    reinterpret_cast<void(__thiscall *)(void *, std::uint32_t)>(table[9])(
        source, record->value_08);
    table = *reinterpret_cast<void ***>(source);
    reinterpret_cast<void(__thiscall *)(void *, std::uint32_t)>(table[10])(
        source, record->value_0c);
    return;
  }
  if (static_cast<int>(::fileChDir(::fileGetHomeDir())) == 0)
    return;
  if (static_cast<int>(::fileChDir("SOUND")) == 0)
    return;
  if (static_cast<int>(::fileChDir("SPCC")) == 0)
    return;
  ::PapyFile *file = nullptr;
  if (static_cast<int>(::libfileOpenRead(&file, name)) != 1)
    return;
  std::uint32_t rate = 0;
  std::uint16_t bits = 0, channels = 0;
  probe_server_wave_header_004ed280(file, &rate, &bits, &channels);
  table = *reinterpret_cast<void ***>(source);
  record->load_required = 0;
  record->value_08 =
      reinterpret_cast<std::uint32_t(__thiscall *)(void *)>(table[11])(source);
  table = *reinterpret_cast<void ***>(source);
  record->value_0c =
      reinterpret_cast<std::uint32_t(__thiscall *)(void *)>(table[20])(source);
  record->value_10 = rate;
  record->value_14 = bits;
  record->value_18 = channels;
  table = *reinterpret_cast<void ***>(source);
  reinterpret_cast<void(__thiscall *)(void *, std::uint32_t)>(table[8])(source, 0);
  ::fileClose(file);
}

// server.exe 00453640.
void release_server_voice_primary_00453640() {
  if (!sound_dispatch_enabled_00731a3a)
    release_server_voice_records(server_voice_primary(), 413);
}

// server.exe 00453680.
void reset_server_voice_primary_00453680() {
  if (sound_dispatch_enabled_00731a3a)
    clear_server_voice_primary_states();
  else
    release_server_voice_records(server_voice_primary(), 413);
}

// server.exe 004537C0.
void release_server_voice_secondary_004537c0() {
  if (!sound_dispatch_enabled_00731a3a)
    release_server_voice_records(server_voice_secondary(), 132);
}

// server.exe 004533F0.
std::uint32_t load_server_voice_primary_004533f0() {
  auto *const primary = server_voice_primary();
  if (sound_dispatch_enabled_00731a3a) {
    for (std::int32_t i = 0; i != 413; ++i) {
      primary[i].name = server_voice_name_004534b0(i);
      primary[i].state = server_voice_state_004534f0(i);
      primary[i].load_required = 1;
      refresh_server_session_voice_00453510(primary + i);
    }
  } else {
    for (std::int32_t i = 0; i != 413; ++i) {
      const char *const name = server_voice_name_004534b0(i);
      void *resource = server_resource_load_wave_00611c70(
          server_resource_manager(), "sound/spcc", name);
      primary[i].resource = resource;
      if (!resource) {
        resource = server_resource_load_wave_00611c70(
            server_resource_manager(), "sound/spcc", "NOISE1.WAV");
        primary[i].resource = resource;
        if (!resource) {
          release_server_voice_primary_00453640();
          return 0;
        }
        primary[i].state = 0;
      } else {
        clear_voice_resource_flag(resource);
        primary[i].state = server_voice_state_004534f0(i);
      }
    }
  }
  return 1;
}

// server.exe 00453700.
std::uint32_t load_server_voice_secondary_00453700() {
  auto *const primary = server_voice_primary();
  auto *const secondary = server_voice_secondary();
  if (sound_dispatch_enabled_00731a3a) {
    for (std::uint32_t i = 0; i != 132; ++i) {
      secondary[i].name = server_voice_secondary_names_00732148[i];
      secondary[i].load_required = 1;
      refresh_server_session_voice_00453510(primary + i);
    }
  } else {
    for (std::uint32_t i = 0; i != 132; ++i) {
      const char *const name = server_voice_secondary_names_00732148[i];
      void *resource = server_resource_load_wave_00611c70(
          server_resource_manager(), "sound/spcc", name);
      secondary[i].resource = resource;
      if (!resource) {
        resource = server_resource_load_wave_00611c70(
            server_resource_manager(), "sound/spcc", "NOISE1.WAV");
        secondary[i].resource = resource;
        if (!resource) {
          release_server_voice_primary_00453640();
          return 0;
        }
      } else {
        clear_voice_resource_flag(resource);
      }
      secondary[i].state = 0;
    }
  }
  return 1;
}

// server.exe 00454890.
void set_server_voice_active_00454890(std::uint8_t value) {
  if (static_cast<std::uint8_t>(mode_0056ddc0()) == 0)
    server_zero_state_00760000[0x0089d4dcu - 0x00760000u] = value;
}

// server.exe 004548F0.
void set_server_voice_text_004548f0(const wchar_t *text) {
  auto &ready = server_zero_state_00760000[0x008a0a2du - 0x00760000u];
  auto *const dst = reinterpret_cast<wchar_t *>(
      server_zero_state_00760000 + (0x008a0ab8u - 0x00760000u));
  ready = 0;
  if (text)
    std::wcscpy(dst, text);
  else
    dst[0] = L'\0';
  ready = 1;
}

} // namespace

// server.exe 00453190 -> 004538C0: initialize SessionVoiceControl when not dedicated.
std::uint32_t __cdecl begin_session_views_00453190() {
  if (static_cast<std::uint8_t>(mode_0056ddc0()) != 0)
    return 1;
  clear_server_voice_primary_states();
  if (load_server_voice_primary_004533f0() == 0)
    return 0;
  if (load_server_voice_secondary_00453700() != 0) {
    // 00454940 clears callback slot [0x0089D4D0].
    *reinterpret_cast<std::uint32_t *>(
        server_zero_state_00760000 + (0x0089d4d0u - 0x00760000u)) = 0;
    set_server_voice_active_00454890(1);
    return 1;
  }
  release_server_voice_primary_00453640();
  return 0;
}

// server.exe 004531A0 -> 00453930: shut down SessionVoiceControl when not dedicated.
void __cdecl end_session_views_004531a0() {
  if (static_cast<std::uint8_t>(mode_0056ddc0()) != 0)
    return;
  set_server_voice_text_004548f0(nullptr);
  set_server_voice_active_00454890(0);
  release_server_voice_secondary_004537c0();
  release_server_voice_primary_00453640();
  reset_server_voice_primary_00453680();
}

} // namespace nr2003::server

namespace nr2003::core::background_detail {
menus::ResourceNodeBase *
    *__thiscall SceneEffectTree::insert_track_scene_sound_005ae310(
        menus::ResourceNodeBase **volatile output,
        TrackSceneSound *const *volatile record) {
  auto &guard = static_cast<volatile std::uint8_t &>(
      server::server_zero_state_00760000[0xfa7dd5 - 0x760000]);
  return insert_scene_effect<server::compare_strings_006c6040,
                             server::register_exit_006c4a50>(
      *this, output, record, guard,
      server::finish_scene_effect_allocator_005ae630);
}
} // namespace nr2003::core::background_detail
