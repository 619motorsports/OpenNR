#include "main_renderer.h"
#include "menus/bff_input.h"

#if defined(NR2003_SERVER_FOREGROUND)
#include "runtime/rts_startup.h"
#include <Windows.h>

extern "C" decltype(&::GetActiveWindow) server_get_active_window_import;
extern "C" decltype(&::GetParent) server_get_parent_import;
extern "C" decltype(&::GetDesktopWindow) server_get_desktop_window_import;
extern "C" decltype(&::GetWindowRect) server_get_window_rect_import;
extern "C" decltype(&::SetWindowPos) server_set_window_pos_import;
extern "C" decltype(&::ShowWindow) server_show_window_import;
extern "C" decltype(&::UpdateWindow) server_update_window_import;
#pragma comment(                                                               \
    linker, "/alternatename:_server_get_active_window_import=__imp__GetActiveWindow@0")
#pragma comment(                                                               \
    linker, "/alternatename:_server_get_parent_import=__imp__GetParent@4")
#pragma comment(                                                               \
    linker, "/alternatename:_server_get_desktop_window_import=__imp__GetDesktopWindow@0")
#pragma comment(                                                               \
    linker, "/alternatename:_server_get_window_rect_import=__imp__GetWindowRect@8")
#pragma comment(                                                               \
    linker, "/alternatename:_server_set_window_pos_import=__imp__SetWindowPos@28")
#pragma comment(                                                               \
    linker, "/alternatename:_server_show_window_import=__imp__ShowWindow@8")
#pragma comment(                                                               \
    linker, "/alternatename:_server_update_window_import=__imp__UpdateWindow@4")
#endif

namespace {

template <unsigned Slot, class Result, class... Args>
Result renderer_call(void *receiver, Args... args) {
  auto *table = *reinterpret_cast<void **volatile *>(receiver);
  using Call = Result(__thiscall *)(void *, Args...);
  return reinterpret_cast<Call>(
      reinterpret_cast<void *volatile *>(table)[Slot / 4])(receiver, args...);
}

void configure_renderer(void *receiver, std::uint32_t value,
                        std::uint32_t enabled) {
  renderer_call<0xec, void>(receiver, value, enabled);
}

void set_renderer_100(void *receiver, std::uint32_t enabled) {
  if (receiver == nullptr)
    return;
  renderer_call<0x100, void>(receiver, enabled);
}

void set_renderer_callbacks(void *receiver, void *first, void *second,
                            void *third) {
  renderer_call<0x3c, void>(receiver, first, second, third);
}
} // namespace

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern void *renderer_00f5d8e4;
extern HWND renderer_window_00f5d8c0;
extern void *renderer_context_00f5d8c4;
extern void *renderer_auxiliary_00f5d8c8;
extern void *renderer_surface_00f5d8cc;
extern volatile std::int32_t renderer_mode_bounds_00f5d8d0;
extern volatile std::int32_t renderer_mode_extent_00f5d8d4;
extern volatile std::int32_t renderer_mode_width_00f5d8d8;
extern volatile std::int32_t renderer_mode_stride_00f5d8dc;
extern "C" decltype(&::rtsGetHandle) server_window_address_006e8544;
#pragma comment(                                                               \
    linker, "/alternatename:_server_window_address_006e8544=__imp_?rtsGetHandle@@YAPAXXZ")

namespace {
constexpr double renderer_mode_aspect_limit =
    0x1.570a3d70a3d71p+0; // Server 006F75D0.

// Server 005CF9AA.
void *__cdecl renderer_window_handle_thunk_005cf9aa() {
  return server_window_address_006e8544();
}

// Server 005D2D90.
std::uint32_t __cdecl attach_renderer_window_005d2d90(HWND window,
                                                      std::uint32_t mode) {
  if (static_cast<std::uint8_t>(mode) != 0) {
    HWND parent = server_get_parent_import(window);
    if (parent == nullptr)
      parent = server_get_desktop_window_import();
    RECT rect{};
    server_get_window_rect_import(parent, &rect);
    server_set_window_pos_import(window, HWND_TOPMOST, 0, 1,
                                 rect.right - rect.left,
                                 rect.bottom - rect.top - 1, 0x41a);
  }
  server_show_window_import(window, 1);
  server_update_window_import(window);
  server_show_window_import(window, 1);

  auto *const renderer = static_cast<void *volatile &>(renderer_00f5d8e4);
  auto *const context = renderer_call<0x04, void *>(renderer, window);
  renderer_context_00f5d8c4 = context;
  if (context == nullptr)
    return 0;
  if (renderer_call<0x1c, std::uint32_t>(
          static_cast<void *volatile &>(renderer_00f5d8e4), context) != 0)
    return 1;
  renderer_call<0x1c, void>(static_cast<void *volatile &>(renderer_00f5d8e4),
                            static_cast<void *>(nullptr));
  renderer_call<0x08, void>(static_cast<void *volatile &>(renderer_00f5d8e4),
                            static_cast<void *volatile &>(renderer_context_00f5d8c4));
  renderer_context_00f5d8c4 = nullptr;
  return 0;
}
} // namespace

// Server 005D2D00.
std::uint32_t __cdecl configure_renderer_005d2d00(
    std::uint32_t attach, std::uint32_t mode, std::uint32_t third,
    std::uint32_t fourth, std::uint32_t fifth, std::uint32_t sixth,
    std::uint32_t seventh) {
  renderer_window_00f5d8c0 = nullptr;
  HWND window = *static_cast<HWND *>(renderer_window_handle_thunk_005cf9aa());
  renderer_window_00f5d8c0 = window;
  if (window == nullptr) {
    window = server_get_active_window_import();
    renderer_window_00f5d8c0 = window;
    if (window == nullptr)
      return 0;
  }
  renderer_call<0x38, std::uint32_t>(
      static_cast<void *volatile &>(renderer_00f5d8e4), mode, window, third,
      fourth, fifth, sixth, seventh, 1u);
  const std::uint32_t result =
      static_cast<std::uint8_t>(attach) != 0
          ? attach_renderer_window_005d2d90(renderer_window_00f5d8c0, mode)
          : 1u;
  register_renderer_clone_005d4d90();
  register_renderer_release_005d4db0();
  return result;
}

std::uint32_t __cdecl query_renderer_modes_005d30b0(void **output,
                                                    std::uint32_t refresh) {
  auto &auxiliary = static_cast<void *volatile &>(renderer_auxiliary_00f5d8c8);
  auto *modes = auxiliary;
  if (modes == nullptr || static_cast<std::uint8_t>(refresh) != 0) {
    if (modes != nullptr) {
      renderer_call<0x04, void>(modes);
      auxiliary = nullptr;
    }
    auto *const renderer = static_cast<void *volatile &>(renderer_00f5d8e4);
    if (renderer_call<0x30, std::uint32_t>(renderer,
                                           &renderer_auxiliary_00f5d8c8) != 1)
      return 0;
    modes = auxiliary;
  }
  *output = modes;
  return 1;
}

void *__cdecl get_renderer_surface_005d3100() {
  return static_cast<void *volatile &>(renderer_surface_00f5d8cc);
}

std::uint32_t __cdecl select_renderer_mode_005d3110(void *mode) {
  auto *const renderer = static_cast<void *volatile &>(renderer_00f5d8e4);
  auto &context = static_cast<void *volatile &>(renderer_context_00f5d8c4);
  if (renderer == nullptr || context == nullptr)
    return 0;

  auto *const selected_context = renderer_call<0x40, void *>(renderer, mode);
  if (selected_context == nullptr)
    return 0;

  static_cast<void *volatile &>(renderer_surface_00f5d8cc) = mode;
  const auto mode_height = renderer_call<0x04, std::int32_t>(mode);
  const auto mode_width = renderer_call<0x00, std::int32_t>(mode);
  const double aspect = static_cast<double>(mode_width) /
                        static_cast<double>(mode_height);
  if (aspect >= renderer_mode_aspect_limit) {
    renderer_mode_width_00f5d8d8 = mode_width;
    const auto mode_extent = static_cast<std::int32_t>(
                                 4u * static_cast<std::uint32_t>(mode_height)) /
                             3;
    renderer_mode_extent_00f5d8d4 = mode_extent;
    const auto difference =
        static_cast<std::int32_t>(static_cast<std::uint32_t>(mode_width) -
                                  static_cast<std::uint32_t>(mode_extent));
    renderer_mode_stride_00f5d8dc = difference / 2;
    renderer_mode_bounds_00f5d8d0 = mode_width / mode_extent;
  }
  context = selected_context;
  return 1;
}

// Server 005D2FB0 dispatches both words to renderer slot EC.
void __cdecl configure_renderer_ec_005d2fb0(std::uint32_t value,
                                            std::uint32_t enabled) {
  configure_renderer(static_cast<void *volatile &>(renderer_00f5d8e4), value,
                     enabled);
}

// Server 005D3570..005D3587.
void __cdecl set_renderer_100_005d3570(std::uint32_t enabled) {
  set_renderer_100(static_cast<void *volatile &>(renderer_00f5d8e4), enabled);
}

// Server 005D3F90..005D3FAA.
void __cdecl set_renderer_callbacks_005d3f90(void *first, void *second,
                                             void *third) {
  set_renderer_callbacks(static_cast<void *volatile &>(renderer_00f5d8e4),
                         first, second, third);
}

// Server 005D3BD0..005D3BDD and 005D31D0..005D31DD.
std::uint32_t __cdecl begin_renderer_e8_005d3bd0() {
  return renderer_call<0xe8, std::uint32_t>(
      static_cast<void *volatile &>(renderer_00f5d8e4));
}

void __cdecl reset_renderer_005d31d0() {
  renderer_call<0x44, void>(static_cast<void *volatile &>(renderer_00f5d8e4));
}

// Server 005D2EF0..005D2F4E.
std::int32_t __cdecl close_renderer_context_005d2ef0() {
  auto &renderer = static_cast<void *volatile &>(renderer_00f5d8e4);
  auto &context = static_cast<void *volatile &>(renderer_context_00f5d8c4);
  auto &auxiliary = static_cast<void *volatile &>(renderer_auxiliary_00f5d8c8);
  if (context != nullptr) {
    renderer_call<0x1c, void>(renderer, 0u);
    auto *const receiver = renderer;
    renderer_call<0x08, void>(receiver, context);
    context = nullptr;
  }
  reset_renderer_005d31d0();
  if (auto *const receiver = auxiliary)
    renderer_call<0x04, void>(receiver);
  auxiliary = nullptr;
  context = nullptr;
  return 1;
}

// Server 005D4000..005D4013 passes the resource out-parameter to slot A4.
std::uint32_t __cdecl create_session_renderer_resource_005d4000(void **output) {
  return renderer_call<0xa4, std::uint32_t>(
      static_cast<void *volatile &>(renderer_00f5d8e4), output);
}
} // namespace nr2003::server
#else
namespace nr2003::menus {

// Main 005D34A0 uses the same call with the Main renderer.
void __cdecl configure_renderer_ec_005d34a0(std::uint32_t value,
                                            std::uint32_t enabled) {
  configure_renderer(static_cast<void *volatile &>(renderer_00f5e874), value,
                     enabled);
}

// Main 005D3A60..005D3A77, 24 bytes. A null renderer makes this call a no-op.
void __cdecl set_renderer_100_005d3a60(std::uint32_t enabled) {
  set_renderer_100(static_cast<void *volatile &>(renderer_00f5e874), enabled);
}

// Main 005D4480..005D449A, 27 bytes.
void __cdecl set_renderer_callbacks_005d4480(void *first, void *second,
                                             void *third) {
  set_renderer_callbacks(static_cast<void *volatile &>(renderer_00f5e874),
                         first, second, third);
}

// Main 005D40C0..005D40CD, 14 bytes. Retain the provider's full status word.
std::uint32_t __cdecl begin_renderer_e8_005d40c0() {
  return renderer_call<0xe8, std::uint32_t>(
      static_cast<void *volatile &>(renderer_00f5e874));
}

} // namespace nr2003::menus
#endif
