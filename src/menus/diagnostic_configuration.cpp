#if defined(NR2003_SERVER_FOREGROUND)
#include "core/session_model_geometry.h"
#else
#include "diagnostic_configuration.h"
#include "audio_backend_two.h"
#endif
#include "core/crt_startup.h"

#include <cstddef>
#include <cstdint>

static_assert(sizeof(void *) == 4);

#pragma runtime_checks("", off)

#if !defined(NR2003_SERVER_FOREGROUND)
#pragma optimize("gty", on)
namespace nr2003::menus {
unsigned char *__cdecl diagnostic_configuration_00656fa0() {
  return diagnostic_configuration_00f9ceb8;
}
} // namespace nr2003::menus
#pragma optimize("", on)
#endif

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
std::int32_t __cdecl register_exit_006c4a50(core::ExitFunction);
void __cdecl delete_no_track_object_00401cf0(void *);
#else
namespace nr2003::core {
#endif
namespace {
struct DiagnosticConfiguration {
  std::uint8_t tag;
  unsigned char *path;
  std::uint32_t length;
  std::uint32_t capacity;
};
static_assert(sizeof(DiagnosticConfiguration) == 0x10);
static_assert(offsetof(DiagnosticConfiguration, tag) == 0 &&
              offsetof(DiagnosticConfiguration, path) == 4 &&
              offsetof(DiagnosticConfiguration, length) == 8 &&
              offsetof(DiagnosticConfiguration, capacity) == 0xC);

#if defined(NR2003_SERVER_FOREGROUND)
constexpr auto diagnostic_offset = 0x00f9bf28u - 0x00760000u;
static_assert(diagnostic_offset % alignof(DiagnosticConfiguration) == 0 &&
              diagnostic_offset + sizeof(DiagnosticConfiguration) <=
                  sizeof(server_zero_state_00760000));
constexpr auto *diagnostic_home = server_zero_state_00760000 + diagnostic_offset;
#else
constexpr auto *diagnostic_home = menus::diagnostic_configuration_00f9ceb8;
using menus::delete_no_track_object_00401cf0;
#endif

#if defined(NR2003_SERVER_FOREGROUND)
void __cdecl clear_diagnostic_006568f0() {
#else
void __cdecl clear_diagnostic_00656de0() {
#endif
  auto &state = *reinterpret_cast<volatile DiagnosticConfiguration *>(diagnostic_home);
  if (auto *const path = state.path) {
    auto *const header = path - 1;
    volatile auto &references = *header;
    const auto count = references;
    if (count == 0)
      delete_no_track_object_00401cf0(header);
    else
      references = static_cast<std::uint8_t>(count - 1);
  }
  state.path = nullptr;
  state.length = 0;
  state.capacity = 0;
}

__declspec(noinline) void __fastcall initialize_diagnostic_configuration(
    std::uint32_t incoming_ecx) {
  auto &state = *reinterpret_cast<volatile DiagnosticConfiguration *>(diagnostic_home);
  state.tag = static_cast<std::uint8_t>(incoming_ecx >> 24);
  state.path = nullptr;
  state.length = 0;
  state.capacity = 0;
}
} // namespace

// CRT row 3543: init consumes the ambient ECX; registration returns the
// registrar's EAX and leaves the registered callback in ECX.
#if defined(NR2003_SERVER_FOREGROUND)
__declspec(naked) void __cdecl cpp_initializer_006568b0() {
#else
__declspec(naked) void __cdecl cpp_initializer_00656da0() {
#endif
  __asm {
    push ecx
    call initialize_diagnostic_configuration
    pop ecx
#if defined(NR2003_SERVER_FOREGROUND)
    push offset clear_diagnostic_006568f0
    call register_exit_006c4a50
#else
    push offset clear_diagnostic_00656de0
    call register_exit_006c4f40
#endif
    pop ecx
    ret
  }
}
} // namespace nr2003::server or nr2003::core
#pragma runtime_checks("", restore)
