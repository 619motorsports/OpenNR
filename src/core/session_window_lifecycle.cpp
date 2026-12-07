#include "../platform/msvc_alias.h"
#if defined(NR2003_SERVER_FOREGROUND)

#include "graphics/main_renderer.h"
#include "graphics/server_startup_image.h"
#include "menus/bff_tree.h"
#include "menus/resource_manager.h"
#include "menus/view_manager_pump.h"
#include "menus/view_registry_geometry.h"
#include "menus/window_services.h"
#include "runtime/rts_startup.h"

#include <cstdint>
#include <new>
#include <windows.h>

namespace nr2003::menus {
struct ViewManager;
}

namespace nr2003::server {

volatile std::uint8_t application_fullscreen_00f718e1;
extern volatile std::uint8_t input_start_flag_00f718e0;
extern volatile std::uint8_t input_draw_enabled_00f718d9;
extern std::uint8_t foreground_input_00f741d8[];
extern std::int32_t show_mode_0075456c;
extern void *renderer_00f5d8e4;

extern std::uint8_t server_zero_state_00760000[0x84f000];

std::int32_t __cdecl register_exit_006c4a50(void(__cdecl *)());

HWND __cdecl main_window_005f4bc0();
void __cdecl configure_renderer_ec_005d2fb0(std::uint32_t, std::uint32_t);
void __cdecl set_renderer_100_005d3570(std::uint32_t);
void __cdecl set_renderer_callbacks_005d3f90(void *, void *, void *);
std::uint32_t __cdecl begin_renderer_e8_005d3bd0();
std::uint32_t __cdecl load_session_window_images_0060e1c0();
std::uint32_t __cdecl begin_resource_manager_006125d0();
menus::ViewManager *__cdecl get_server_view_0060e6d0();
std::int32_t __cdecl initialize_view_input_rings_0061a0e0();
std::uint8_t __cdecl begin_window_dialogs_00603900();
void __cdecl end_resource_manager_006125e0();
void __cdecl reset_renderer_005d31d0();
std::int32_t __cdecl close_renderer_context_005d2ef0();
void __cdecl cleanup_view_manager_0060e760();
void __cdecl end_primary_registry_00611490();
void __cdecl release_session_window_images_0060e310();

void __cdecl write_track_position_005f53e0(void *, const void *);
std::uint32_t __cdecl calculate_track_coordinates_00514c0a(
    float *, float *, float *, float *, float *, float *, float *, float *,
    float *, float *, float *, std::uint32_t, std::uint32_t, std::uint32_t);
std::uint32_t __cdecl convert_track_position_0051321a(
    void *, void *, void *, void *, void *, void *, void *, void *, void *,
    void *, void *, volatile std::uint32_t *, volatile std::uint32_t *,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);

namespace {
using menus::Resource;
using menus::ResourceNodeBase;
using menus::ResourceTree;
using menus::pump_detail::field;
using menus::pump_detail::invoke;

template <class Result, class... Args>
Result call_mode_slot(void *receiver, std::size_t slot, Args... args) {
  const auto *table = field<const volatile std::uintptr_t *>(receiver, 0);
  using Method = Result(__thiscall *)(void *, Args...);
  return reinterpret_cast<Method>(table[slot / 4])(receiver, args...);
}

constexpr char layout_directory_00755544[] = "layout";
constexpr char loading_image_0075554c[] = "art\\loading_message.stp";
constexpr char cursor_image_00755564[] = "cursor_nrml.stp";
constexpr char busy_image_00755574[] = "cursor_busy.stp";

// Server 005D3440..005D3482 consumes the input only when a renderer exists.
std::uint32_t bind_window_image_005d3440(StartupImage *image,
                                         void *volatile *output) {
  auto *renderer = static_cast<void *volatile &>(renderer_00f5d8e4);
  if (!renderer)
    return 0;
  using Bind =
      std::uint32_t(__thiscall *)(void *, void *volatile *, StartupImage *);
  auto *table = field<const volatile std::uintptr_t *>(renderer, 0);
  const auto status =
      reinterpret_cast<Bind>(table[0x110 / 4])(renderer, output, image);
  const auto remaining = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(image->references) - 1u);
  image->references = remaining;
  if (remaining <= 0)
    image->methods[0](image, nullptr, 1u);
  return status == 1 ? 1u : 0u;
}

template <std::uint32_t Address, class T> volatile T &session_state() {
  constexpr std::uint32_t base = 0x00760000;
  NR_ASSERT_LAYOUT_32((Address >= base && Address - base + sizeof(T) <=
                                       sizeof(server_zero_state_00760000)), "");
  return *reinterpret_cast<volatile T *>(server_zero_state_00760000 +
                                         (Address - base));
}

__forceinline void release_dialog_slot(void *volatile &slot) {
  if (auto *dialog = slot) {
    call_mode_slot<void *>(dialog, 0x1c, 1u);
    slot = nullptr;
  }
}

// The two registered Server teardown callbacks contain only RET.
void __cdecl finish_pointer_allocator_00612e70() {}
void __cdecl finish_name_allocator_00612e60() {}

template <auto Finish>
void register_resource_allocator(volatile std::uint8_t &guard,
                                 std::uint8_t flags) {
  if ((flags & 1u) == 0) {
    guard = flags | 1u;
    register_exit_006c4a50(Finish);
  }
}

template <auto Finish>
void free_resource_node(ResourceNodeBase *node, volatile std::uint8_t &guard,
                        std::uint8_t flags) {
  register_resource_allocator<Finish>(guard, flags);
  if (auto *name = field<void *>(node, 0x10))
    ::_memFree(name);
  register_resource_allocator<Finish>(guard, guard);
  ::_memFree(node);
}

// Server 00612E80 and 00612F20 clear separate trees and use separate exit
// guards.
template <auto Finish>
void clear_resource_nodes(ResourceTree &tree, ResourceNodeBase *node,
                          volatile std::uint8_t &guard) {
  if (auto *left = field<ResourceNodeBase *>(node, 8))
    clear_resource_nodes<Finish>(tree, left, guard);
  auto *right = field<ResourceNodeBase *>(node, 0x0c);
  field<ResourceNodeBase *>(node, 8) = nullptr;
  if (right)
    clear_resource_nodes<Finish>(tree, right, guard);
  const auto flags = guard;
  field<ResourceNodeBase *>(node, 0x0c) = nullptr;
  free_resource_node<Finish>(node, guard, flags);
  auto &count = static_cast<volatile std::uint32_t &>(tree.count);
  count = count - 1u;
}

template <auto Finish>
void clear_resource_tree(ResourceTree &tree, volatile std::uint8_t &guard) {
  auto &root = static_cast<ResourceNodeBase *volatile &>(tree.sentinel.left);
  if (auto *node = root) {
    clear_resource_nodes<Finish>(tree, node, guard);
    root = nullptr;
  }
  root = nullptr;
  static_cast<volatile std::uint32_t &>(tree.count) = 0;
}

// Server 00611960..00611A5B unlinks each pointer node before notifying the
// resource.
void dispose_resource_manager_00611960(menus::ResourceManager &manager) {
  auto &pointer_allocator_guard_00fad7d9 =
      session_state<0x00fad7d9, std::uint8_t>();
  auto &name_allocator_guard_00fad799 =
      session_state<0x00fad799, std::uint8_t>();
  auto &tree = manager.by_pointer;
  auto &count = static_cast<volatile std::uint32_t &>(tree.count);
  auto size = count;
  while (static_cast<std::int32_t>(size) > 0) {
    auto *node = static_cast<ResourceNodeBase *volatile &>(tree.sentinel.left);
    if (node) {
      while (auto *left = field<ResourceNodeBase *>(node, 8))
        node = left;
    } else {
      node = &tree.sentinel;
    }
    auto *resource = field<Resource *>(node, 0x14);
    menus::bff_successor_0045b280(node);
    count = count - 1u;
    tree.sentinel.remove_10012af0(node);
    const auto flags = pointer_allocator_guard_00fad7d9;
    field<ResourceNodeBase *>(node, 8) = nullptr;
    field<ResourceNodeBase *>(node, 0x0c) = nullptr;
    field<ResourceNodeBase *>(node, 4) = nullptr;
    free_resource_node<finish_pointer_allocator_00612e70>(
        node, pointer_allocator_guard_00fad7d9, flags);
    if (resource) {
      auto *table = field<const volatile std::uintptr_t *>(resource, 0);
      reinterpret_cast<void(__thiscall *)(Resource *, std::uint32_t)>(table[2])(
          resource, 1u);
    }
    size = count;
  }
  clear_resource_tree<finish_name_allocator_00612e60>(
      manager.by_name, name_allocator_guard_00fad799);
  clear_resource_tree<finish_pointer_allocator_00612e70>(
      tree, pointer_allocator_guard_00fad7d9);
}
} // namespace

// Server 006125D0 / 006118C0 / 00611930.
std::uint32_t __cdecl begin_resource_manager_006125d0() {
  auto &resource_manager_state_00f719a0 =
      session_state<0x00f719a0, menus::ResourceManager *>();
  if (resource_manager_state_00f719a0)
    return 1;
  void *allocation;
  if (::_memAlloc(&allocation, sizeof(menus::ResourceManager)) == 0 ||
      !allocation) {
    resource_manager_state_00f719a0 = nullptr;
    return 0;
  }
  auto *manager = ::new (allocation) menus::ResourceManager;
  auto &pointer = manager->by_pointer;
  auto &name = manager->by_name;
  pointer.count = 0;
  pointer.sentinel = {0, &pointer.sentinel, nullptr, nullptr};
  name.count = 0;
  name.sentinel = {0, &name.sentinel, nullptr, nullptr};
  resource_manager_state_00f719a0 = manager;
  return 1;
}

// Server 006125E0 / 00611900 captures the manager before releasing callbacks.
void __cdecl end_resource_manager_006125e0() {
  auto &resource_manager_state_00f719a0 =
      session_state<0x00f719a0, menus::ResourceManager *>();
  if (auto *manager = resource_manager_state_00f719a0) {
    dispose_resource_manager_00611960(*manager);
    ::_memFree(manager);
    resource_manager_state_00f719a0 = nullptr;
  }
}

// Server 0060E1C0..0060E2CC. Unwind only the images that were bound.
std::uint32_t __cdecl load_session_window_images_0060e1c0() {
  auto &session_cursor_image_00f71880 = session_state<0x00f71880, void *>();
  auto &session_busy_image_00f71884 = session_state<0x00f71884, void *>();
  auto &session_loading_image_00f718f0 = session_state<0x00f718f0, void *>();
  session_cursor_image_00f71880 = nullptr;
  session_busy_image_00f71884 = nullptr;
  if (::fileChDir(::fileGetHomeDir()) != 0 &&
      ::fileChDir(layout_directory_00755544) != 0) {
    StartupImage *image = nullptr;
    if (load_startup_image_path_005d3590(loading_image_0075554c, &image) == 1 &&
        bind_window_image_005d3440(image, &session_loading_image_00f718f0) ==
            1) {
      if (load_startup_image_path_005d3590(cursor_image_00755564, &image) ==
              1 &&
          bind_window_image_005d3440(image, &session_cursor_image_00f71880) ==
              1) {
        if (load_startup_image_path_005d3590(busy_image_00755574, &image) ==
            1) {
          if (bind_window_image_005d3440(image, &session_busy_image_00f71884) ==
              1)
            return 1;
          session_busy_image_00f71884 = nullptr;
        }
        invoke(session_cursor_image_00f71880, 4);
        session_cursor_image_00f71880 = nullptr;
      }
      invoke(session_loading_image_00f718f0, 4);
      session_loading_image_00f718f0 = nullptr;
    }
  }
  session_cursor_image_00f71880 = nullptr;
  session_busy_image_00f71884 = nullptr;
  return 0;
}

// Server 0060E310..0060E353 captures loading before clearing both cursor slots.
void __cdecl release_session_window_images_0060e310() {
  auto &session_cursor_image_00f71880 = session_state<0x00f71880, void *>();
  auto &session_busy_image_00f71884 = session_state<0x00f71884, void *>();
  auto &session_loading_image_00f718f0 = session_state<0x00f718f0, void *>();
  if (auto *cursor = session_cursor_image_00f71880)
    invoke(cursor, 4);
  if (auto *busy = session_busy_image_00f71884)
    invoke(busy, 4);
  auto *loading = session_loading_image_00f718f0;
  session_cursor_image_00f71880 = nullptr;
  session_busy_image_00f71884 = nullptr;
  if (loading)
    invoke(loading, 4);
  session_loading_image_00f718f0 = nullptr;
}

namespace {
template <bool refresh_view>
void *choose_window_mode(std::uint32_t width, std::uint32_t height,
                         std::uint32_t format) {
  void *modes;
  if (query_renderer_modes_005d30b0(&modes, 0) != 1 ||
      call_mode_slot<std::uint32_t>(modes, 8) == 0)
    return nullptr;

  std::uint32_t index = 0;
  do {
    auto *mode = call_mode_slot<void *>(modes, 0xC, index);
    if (call_mode_slot<std::uint32_t>(mode, 0) == width &&
        call_mode_slot<std::uint32_t>(mode, 4) == height &&
        ((refresh_view && format == UINT32_MAX) ||
         call_mode_slot<std::uint32_t>(mode, 8) == format) &&
        ((refresh_view && mode == get_renderer_surface_005d3100()) ||
         select_renderer_mode_005d3110(mode) == 1))
      return mode;
    ++index;
  } while (index < call_mode_slot<std::uint32_t>(modes, 8));
  return nullptr;
}
} // namespace

// Server 0060E130..0060E1B9 always matches format and applies the mode.
void *__cdecl select_session_window_mode_0060e130(std::uint32_t width,
                                                  std::uint32_t height,
                                                  std::uint32_t format) {
  return choose_window_mode<false>(width, height, format);
}

// Server 0060E8E0..0060E9D7 also updates pointer and registry geometry.
std::uint32_t __fastcall select_view_mode_0060e8e0(menus::ViewManager *, void *,
                                                   std::uint32_t width,
                                                   std::uint32_t height,
                                                   std::uint32_t format) {
  auto *mode = choose_window_mode<true>(width, height, format);
  if (!mode)
    return 0;
  const auto right = call_mode_slot<std::uint32_t>(mode, 0) - 1u;
  const auto bottom = call_mode_slot<std::uint32_t>(mode, 4) - 1u;
  set_foreground_rectangle_00619540(foreground_input_00f741d8, nullptr, 0, 0,
                                    right, bottom);
  refresh_registry_geometry_00610620(get_view_registry_006103a0(), nullptr);
  return 1;
}

// Server 0060DFD0..0060E12F. The renderer gets the complete options word;
// the window geometry and show behavior use only its low byte.
std::uint32_t __cdecl
begin_session_window_0060dfd0(std::uint32_t width, std::uint32_t height,
                              std::uint32_t format, std::uint32_t mode,
                              std::uint32_t options, std::uint32_t adapter) {
  application_fullscreen_00f718e1 = static_cast<std::uint8_t>(mode);
  if (configure_renderer_005d2d00(1, options, adapter, width, height, format,
                                  1) != 1)
    return 0;
  configure_renderer_ec_005d2fb0(0, 1);
  set_renderer_100_005d3570(1);
  if (!select_session_window_mode_0060e130(width, height, format))
    goto close_context;
  set_renderer_callbacks_005d3f90(
      reinterpret_cast<void *>(write_track_position_005f53e0),
      reinterpret_cast<void *>(calculate_track_coordinates_00514c0a),
      reinterpret_cast<void *>(convert_track_position_0051321a));
  begin_renderer_e8_005d3bd0();
  if (load_session_window_images_0060e1c0() != 1)
    goto close_context;
  if (begin_resource_manager_006125d0() == 0)
    goto reset_renderer;
  if (!get_server_view_0060e6d0())
    goto end_resources;
  if (select_view_mode_0060e8e0(get_server_view_0060e6d0(), nullptr, width,
                                height, format) == 0)
    goto end_resources;
  {
    const bool inset = static_cast<std::uint8_t>(options) == 0;
    const auto offset = inset ? -30 : 0;
    const auto padding = inset ? 30u : 0u;
    if (begin_foreground_input_006192e0(
            foreground_input_00f741d8, nullptr, offset, offset,
            static_cast<std::int32_t>(width + padding),
            static_cast<std::int32_t>(height + padding), 3) == 0)
      goto end_resources;
    if (initialize_view_input_rings_0061a0e0() == 0)
      goto end_foreground;
    input_draw_enabled_00f718d9 = 0;
    // The dialog-failure edge first calls 0061A120, a bare RET.
    if (begin_window_dialogs_00603900() == 0)
      goto end_foreground;
    const auto show =
        static_cast<const volatile std::int32_t &>(show_mode_0075456c);
    if (inset && (show == SW_MINIMIZE || show == SW_SHOWMINIMIZED ||
                  show == SW_SHOWMINNOACTIVE))
      ::ShowWindow(main_window_005f4bc0(), SW_MINIMIZE);
  }
  input_start_flag_00f718e0 = 1;
  input_draw_enabled_00f718d9 = 1;
  return 1;

end_foreground:
  end_foreground_input_00619340(foreground_input_00f741d8, nullptr);
end_resources:
  end_resource_manager_006125e0();
reset_renderer:
  reset_renderer_005d31d0();
close_context:
  close_renderer_context_005d2ef0();
  return 0;
}

// Server 006039E0..00603A75. Release each object before clearing its slot.
__declspec(noinline) void __cdecl end_window_dialogs_006039e0() {
  release_dialog_slot(session_state<0x00f7183c, void *>());
  release_dialog_slot(session_state<0x00f71840, void *>());
  release_dialog_slot(session_state<0x00f71844, void *>());
  release_dialog_slot(session_state<0x00f71848, void *>());
  release_dialog_slot(session_state<0x00f7184c, void *>());
  release_dialog_slot(session_state<0x00f71834, void *>());
  session_state<0x00f71830, void *>() = nullptr;
}

// Server 0060E2D0..0060E303.
void __cdecl end_session_window_0060e2d0() {
  input_start_flag_00f718e0 = 0;
  end_window_dialogs_006039e0();
  end_foreground_input_00619340(foreground_input_00f741d8, nullptr);
  cleanup_view_manager_0060e760();
  end_primary_registry_00611490();
  // 0061A120 has no ring teardown work.
  end_resource_manager_006125e0();
  release_session_window_images_0060e310();
  close_renderer_context_005d2ef0();
}

} // namespace nr2003::server

#else

#include "application.h"
#include "game_server_track_initialize.h"
#include "game_session_lifecycle.h"
#include "graphics/main_renderer.h"
#include "menus/application_view_session.h"
#include "menus/window_services.h"
#include "physics/track_frame.h"
#include "session_window_lifecycle.h"
#include "task_state_exchange.h"

namespace nr2003::core {
extern std::uint8_t input_start_flag_00f72870[];

// Main 0060E4C0..0060E61F.
std::uint32_t __cdecl
begin_session_window_0060e4c0(std::uint32_t width, std::uint32_t height,
                              std::uint32_t format, std::uint32_t mode,
                              std::uint32_t options, std::uint32_t adapter) {
  const auto saved_adapter = static_cast<volatile std::uint32_t &>(adapter);
  const auto saved_options = static_cast<volatile std::uint32_t &>(options);
  const auto saved_format = static_cast<volatile std::uint32_t &>(format);
  const auto saved_mode =
      *reinterpret_cast<const volatile std::uint8_t *>(&mode);
  auto saved_height = static_cast<volatile std::uint32_t &>(height);
  auto saved_width = static_cast<volatile std::uint32_t &>(width);
  std::int32_t offset;
  std::int32_t show;
  menus::ViewManager *manager;
  *reinterpret_cast<volatile std::uint8_t *>(
      menus::application_fullscreen_00f72871) = saved_mode;
  if (menus::configure_renderer_005d31f0(1, saved_options, saved_adapter,
                                         saved_width, saved_height,
                                         saved_format, 1) != 1)
    return 0;
  menus::configure_renderer_ec_005d34a0(0, 1);
  menus::set_renderer_100_005d3a60(1);
  if (select_session_window_mode_0060e620(saved_width, saved_height,
                                          saved_format) == nullptr)
    goto close_context;
  menus::set_renderer_callbacks_005d4480(
      reinterpret_cast<void *>(write_track_position_005f58d0),
      reinterpret_cast<void *>(
          nr::physics::calculate_track_coordinates_005150fa),
      reinterpret_cast<void *>(convert_track_position_0051370a));
  menus::begin_renderer_e8_005d40c0();
  if (load_session_window_images_0060e6b0() != 1)
    goto close_context;
  if (menus::begin_resource_manager_00612ac0() == 0)
    goto reset_renderer;
  if (menus::get_view_manager_0060ebc0() == nullptr)
    goto end_resources;
  manager = menus::get_view_manager_0060ebc0();
  if (menus::select_view_mode_0060edd0(manager, nullptr, saved_width,
                                       saved_height, saved_format) == 0)
    goto end_resources;
  if (static_cast<std::uint8_t>(saved_options) == 0) {
    saved_height += 30;
    saved_width += 30;
  }
  offset = static_cast<std::uint8_t>(saved_options) == 0 ? -30 : 0;
  if (menus::begin_foreground_input_006197d0(
          game_foreground_view_00f75168, nullptr, offset, offset,
          static_cast<std::int32_t>(saved_width),
          static_cast<std::int32_t>(saved_height), 3) == 0)
    goto end_resources;
  if (menus::begin_view_event_rings_0061a5d0() == 0)
    goto end_foreground;
  *reinterpret_cast<volatile std::uint8_t *>(
      menus::view_draw_enabled_00f72869) = 0;
  if (menus::begin_window_dialogs_00603df0() == 0)
    goto end_events;
  show = show_mode_005f50d0();
  if (static_cast<std::uint8_t>(saved_options) == 0 &&
      (show == 6 || show == 2 || show == 7))
    ::ShowWindow(main_window_005f50b0(), 6);
  *reinterpret_cast<volatile std::uint8_t *>(input_start_flag_00f72870) = 1;
  *reinterpret_cast<volatile std::uint8_t *>(
      menus::view_draw_enabled_00f72869) = 1;
  return 1;

end_events:
  menus::end_view_event_rings_0061a610();
end_foreground:
  menus::end_foreground_input_00619830(game_foreground_view_00f75168, nullptr);
end_resources:
  menus::end_resource_manager_00612ad0();
reset_renderer:
  menus::reset_renderer_005d36c0();
close_context:
  menus::close_renderer_context_005d33e0();
  return 0;
}

// Main 0060E7C0..0060E7F3.
void __cdecl end_session_window_0060e7c0() {
  *reinterpret_cast<volatile std::uint8_t *>(input_start_flag_00f72870) = 0;
  menus::end_window_dialogs_00603ed0();
  menus::end_foreground_input_00619830(game_foreground_view_00f75168, nullptr);
  menus::cleanup_view_manager_0060ec50();
  menus::end_primary_registry_00611980();
  menus::end_view_event_rings_0061a610();
  menus::end_resource_manager_00612ad0();
  release_session_window_images_0060e800();
  menus::close_renderer_context_005d33e0();
}
} // namespace nr2003::core

#endif
